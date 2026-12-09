#include "MainWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStatusBar>
#include <QIntValidator>
#include <QMessageBox>
#include <QFrame>
#include <QTimer>
#include <algorithm>

namespace {
constexpr int kMaxBatchInsert = 200;
constexpr int kMaxTotalNodes = 3000;
}

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
  setWindowTitle("Визуализатор деревьев поиска");
  resize(1180, 740);

  auto* central = new QWidget(this);
  auto* root_layout = new QVBoxLayout(central);
  root_layout->setContentsMargins(10, 8, 10, 8);
  root_layout->setSpacing(8);

  // Панель вкладок
  tab_bar_ = new QTabBar(this);
  tab_bar_->addTab("AVL");
  tab_bar_->addTab("RB");
  tab_bar_->addTab("Treap");
  tab_bar_->addTab("Splay");
  tab_bar_->addTab("B-tree");
  tab_bar_->setExpanding(false);

  // Панель инструментов
  auto* controls_frame = new QFrame(this);
  controls_frame->setObjectName("controls");
  controls_frame->setFrameShape(QFrame::StyledPanel);
  auto* bar = new QHBoxLayout;
  bar->setContentsMargins(8, 6, 8, 6);
  bar->setSpacing(8);

  key_input_ = new QLineEdit(this);
  key_input_->setPlaceholderText("Ключ");
  key_input_->setValidator(new QIntValidator(-1000000000, 1000000000, this));
  key_input_->setFixedWidth(100);

  insert_btn_ = new QPushButton("Вставить", this);
  insert_btn_->setObjectName("primary");

  random_spin_ = new QSpinBox(this);
  random_spin_->setRange(1, kMaxBatchInsert);
  random_spin_->setValue(15);
  random_spin_->setPrefix("N: ");
  random_spin_->setFixedWidth(85);

  random_btn_ = new QPushButton("Случайные", this);

  delete_btn_ = new QPushButton("Удалить выбранный", this);
  delete_btn_->setEnabled(false);

  clear_btn_ = new QPushButton("Очистить", this);

  layout_combo_ = new QComboBox(this);
  layout_combo_->addItem("Вид: Баланс ширина/высота", static_cast<int>(LayoutMode::Balanced));
  layout_combo_->addItem("Вид: Классический In-Order", static_cast<int>(LayoutMode::InOrder));

  fit_btn_ = new QPushButton("По размеру окна", this);

  btree_t_spin_ = new QSpinBox(this);
  btree_t_spin_->setRange(2, 12);
  btree_t_spin_->setValue(manager_.get_btree_t());
  btree_t_spin_->setPrefix("t: ");
  btree_t_spin_->setToolTip("Минимальная степень B-дерева (t >= 2)");
  btree_t_spin_->setFixedWidth(75);
  btree_t_spin_->setVisible(false);

  bar->addWidget(key_input_);
  bar->addWidget(insert_btn_);
  bar->addSpacing(8);
  bar->addWidget(random_spin_);
  bar->addWidget(random_btn_);
  bar->addSpacing(8);
  bar->addWidget(delete_btn_);
  bar->addWidget(clear_btn_);
  bar->addStretch();
  auto* view_bar = new QHBoxLayout;
  view_bar->setSpacing(8);
  view_bar->addWidget(layout_combo_);
  view_bar->addWidget(fit_btn_);
  view_bar->addWidget(btree_t_spin_);
  view_bar->addStretch();
  auto* controls_layout = new QVBoxLayout;
  controls_layout->setContentsMargins(0, 0, 0, 0);
  controls_layout->addLayout(bar);
  controls_layout->addLayout(view_bar);
  controls_frame->setLayout(controls_layout);

  canvas_ = new TreeCanvas(this);

  root_layout->addWidget(tab_bar_);
  root_layout->addWidget(controls_frame);
  root_layout->addWidget(canvas_, 1);
  setCentralWidget(central);

  // Строка состояния
  status_selected_ = new QLabel("Выбрано: нет", this);
  status_count_ = new QLabel("Вершин: 0 / 3000", this);
  status_zoom_ = new QLabel("Масштаб: 100%", this);
  statusBar()->addWidget(status_selected_, 1);
  statusBar()->addPermanentWidget(status_count_);
  statusBar()->addPermanentWidget(status_zoom_);

  // Минималистичная светлая тема
  setStyleSheet(R"(
    QMainWindow { background: #e2e8f0; color: #0f172a; }
    QTabBar::tab {
      background: #f1f5f9;
      color: #334155;
      padding: 7px 18px;
      border: 1px solid #94a3b8;
      border-bottom: none;
      border-top-left-radius: 6px;
      border-top-right-radius: 6px;
      margin-right: 3px;
      font-weight: 600;
    }
    QTabBar::tab:selected {
      background: #2563eb;
      color: #ffffff;
      border-color: #2563eb;
    }
    QFrame#controls {
      background: #f8fafc;
      border: 1px solid #e2e8f0;
      border-radius: 6px;
    }
    QPushButton {
      background: #ffffff;
      border: 1px solid #94a3b8;
      border-radius: 5px;
      padding: 7px 12px;
      color: #0f172a;
      font-weight: 500;
    }
    QPushButton#primary { background: #1d4ed8; color: white; border-color: #1e40af; }
    QPushButton#primary:hover { background: #1e40af; }
    QLineEdit:focus, QSpinBox:focus, QComboBox:focus { border: 1px solid #2563eb; }
    QStatusBar { color: #0f172a; background: #e2e8f0; }
    QPushButton:hover:enabled {
      background: #eff6ff;
      border-color: #93c5fd;
    }
    QPushButton:disabled {
      color: #94a3b8;
      background: #f1f5f9;
    }
    QLineEdit, QSpinBox, QComboBox {
      background: #ffffff;
      border: 1px solid #94a3b8;
      border-radius: 5px;
      padding: 6px 8px;
      color: #0f172a;
    }
  )");

  connect(btree_t_spin_, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::onBTreeTChanged);
  connect(tab_bar_, &QTabBar::currentChanged, this, &MainWindow::onTabChanged);
  connect(insert_btn_, &QPushButton::clicked, this, &MainWindow::onInsertClicked);
  connect(key_input_, &QLineEdit::returnPressed, this, &MainWindow::onInsertClicked);
  connect(random_btn_, &QPushButton::clicked, this, &MainWindow::onRandomClicked);
  connect(delete_btn_, &QPushButton::clicked, this, &MainWindow::onDeleteClicked);
  connect(clear_btn_, &QPushButton::clicked, this, &MainWindow::onClearClicked);
  connect(layout_combo_, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onLayoutChanged);
  connect(fit_btn_, &QPushButton::clicked, canvas_, &TreeCanvas::fitTree);
  connect(canvas_, &TreeCanvas::keyClicked, this, &MainWindow::onKeySelected);
  connect(canvas_, &TreeCanvas::zoomChanged, this, [this](double z) {
    status_zoom_->setText(QString("Масштаб: %1%").arg(qRound(z * 100)));
  });

  refreshView(false);
  QTimer::singleShot(0, canvas_, &TreeCanvas::fitTree);
}

void MainWindow::onTabChanged(int index) {
  TreeKind kind = TreeKind::AVL;
  switch (index) {
    case 0: kind = TreeKind::AVL; break;
    case 1: kind = TreeKind::RB; break;
    case 2: kind = TreeKind::TREAP; break;
    case 3: kind = TreeKind::SPLAY; break;
    case 4: kind = TreeKind::BTREE; break;
  }
  btree_t_spin_->setVisible(kind == TreeKind::BTREE);
  manager_.set_kind(kind);
  refreshView(true);
}

void MainWindow::onBTreeTChanged(int new_t) {
  manager_.set_btree_t(new_t);
  refreshView(true);
}

void MainWindow::onInsertClicked() {
  QString text = key_input_->text().trimmed();
  if (text.isEmpty()) return;

  bool ok = false;
  int val = text.toInt(&ok);
  if (!ok) return;

  const auto& keys = manager_.get_keys();
  if (static_cast<int>(keys.size()) >= kMaxTotalNodes) {
    QMessageBox::information(this, "Лимит вершин", QString("Достигнут максимум в %1 вершин.").arg(kMaxTotalNodes));
    return;
  }

  if (std::find(keys.begin(), keys.end(), val) != keys.end()) {
    QMessageBox::information(this, "Дубликат", QString("Вершина с ключом %1 уже есть в дереве.").arg(val));
    return;
  }

  manager_.insert_key(val);
  key_input_->clear();
  refreshView(manager_.get_keys().size() == 1);
}

void MainWindow::onRandomClicked() {
  int current = static_cast<int>(manager_.get_keys().size());
  int remaining = kMaxTotalNodes - current;
  if (remaining <= 0) {
    QMessageBox::information(this, "Лимит вершин", QString("Достигнут максимум в %1 вершин.").arg(kMaxTotalNodes));
    return;
  }

  int count = std::min(random_spin_->value(), remaining);
  manager_.insert_random(count, 1, 99999);
  refreshView(true);
}

void MainWindow::onDeleteClicked() {
  if (!selected_key_.has_value()) return;
  int key = *selected_key_;
  selected_key_.reset();
  manager_.erase_key(key);
  refreshView(false); // при удалении не центруем камеру принудительно
}

void MainWindow::onClearClicked() {
  selected_key_.reset();
  manager_.clear();
  refreshView(true);
}

void MainWindow::onLayoutChanged(int) {
  refreshView(false);
}

void MainWindow::onKeySelected(std::optional<int> key) {
  selected_key_ = key;
  refreshView(false);
}

void MainWindow::refreshView(bool fit_camera) {
  auto mode = static_cast<LayoutMode>(layout_combo_->currentData().toInt());
  canvas_->renderTree(manager_, mode, selected_key_);
  if (fit_camera) {
    canvas_->fitTree();
  }
  updateStatusBar();
}

void MainWindow::updateStatusBar() {
  if (selected_key_.has_value()) {
    status_selected_->setText(QString("Выбрано: %1 (ЛКМ по пустому месту — снять выделение, колёсико — масштаб, перетаскивание — прокрутка)").arg(*selected_key_));
    delete_btn_->setEnabled(true);
  } else {
    status_selected_->setText("Выбрано: нет (кликните по вершине для выбора; перетаскивание мышью — прокрутка)");
    delete_btn_->setEnabled(false);
  }
  status_count_->setText(QString("Вершин: %1 / %2").arg(static_cast<int>(manager_.get_keys().size())).arg(kMaxTotalNodes));
}