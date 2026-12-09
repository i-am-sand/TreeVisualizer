#include "TreeCanvas.h"
#include <QPainter>
#include <QWheelEvent>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QFontMetrics>
#include <algorithm>
#include <cmath>

namespace {

struct VisualNode {
  std::vector<int> keys;
  QString color_tag; // "default", "red", "black", "btree"
  std::vector<int> children;
  int left = -1;
  int right = -1;
  int depth = 0;

  double x = 0.0;
  double y = 0.0;
  double w = 48.0;
  double h = 48.0;
  double subtree_w = 48.0;
};

int buildVisualAVL(AVLNode* v, int depth, std::vector<VisualNode>& out) {
  if (!v) return -1;
  int id = static_cast<int>(out.size());
  out.push_back(VisualNode{});
  int l = buildVisualAVL(v->left, depth + 1, out);
  int r = buildVisualAVL(v->right, depth + 1, out);

  out[id].keys = {v->key};
  out[id].color_tag = "default";
  out[id].depth = depth;
  out[id].left = l;
  out[id].right = r;
  if (l != -1) out[id].children.push_back(l);
  if (r != -1) out[id].children.push_back(r);
  return id;
}

int buildVisualRB(RBNode* v, int depth, std::vector<VisualNode>& out) {
  if (!v) return -1;
  int id = static_cast<int>(out.size());
  out.push_back(VisualNode{});
  int l = buildVisualRB(v->left, depth + 1, out);
  int r = buildVisualRB(v->right, depth + 1, out);

  out[id].keys = {v->key};
  out[id].color_tag = v->red ? "red" : "black";
  out[id].depth = depth;
  out[id].left = l;
  out[id].right = r;
  if (l != -1) out[id].children.push_back(l);
  if (r != -1) out[id].children.push_back(r);
  return id;
}

int buildVisualSplay(SplayNode* v, int depth, std::vector<VisualNode>& out) {
  if (!v) return -1;
  int id = static_cast<int>(out.size());
  out.push_back(VisualNode{});
  int l = buildVisualSplay(v->left, depth + 1, out);
  int r = buildVisualSplay(v->right, depth + 1, out);

  out[id].keys = {v->key};
  out[id].color_tag = "default";
  out[id].depth = depth;
  out[id].left = l;
  out[id].right = r;
  if (l != -1) out[id].children.push_back(l);
  if (r != -1) out[id].children.push_back(r);
  return id;
}

int buildVisualTreap(TreapNode* v, int depth, std::vector<VisualNode>& out) {
  if (!v) return -1;
  int id = static_cast<int>(out.size());
  out.push_back(VisualNode{});
  int l = buildVisualTreap(v->left, depth + 1, out);
  int r = buildVisualTreap(v->right, depth + 1, out);

  out[id].keys = {v->key};
  out[id].color_tag = "default";
  out[id].depth = depth;
  out[id].left = l;
  out[id].right = r;
  if (l != -1) out[id].children.push_back(l);
  if (r != -1) out[id].children.push_back(r);
  return id;
}

int buildVisualBTree(BTreeNode* v, int depth, std::vector<VisualNode>& out) {
  if (!v) return -1;
  int id = static_cast<int>(out.size());
  out.push_back(VisualNode{});
  std::vector<int> ch_ids;
  for (BTreeNode* ch : v->children) {
    int cid = buildVisualBTree(ch, depth + 1, out);
    if (cid != -1) ch_ids.push_back(cid);
  }
  out[id].keys = v->keys;
  out[id].color_tag = "btree";
  out[id].depth = depth;
  out[id].children = std::move(ch_ids);
  return id;
}

} // namespace

NodeItem::NodeItem(const std::vector<int>& keys,
                   const std::vector<bool>& selected_flags,
                   double width,
                   double height,
                   bool is_btree,
                   const QString& color_tag,
                   int font_size)
    : keys_(keys),
      selected_(selected_flags),
      w_(width),
      h_(height),
      is_btree_(is_btree),
      color_tag_(color_tag),
      font_size_(font_size) {
  setZValue(2.0);
  setCursor(Qt::PointingHandCursor);
}

QRectF NodeItem::boundingRect() const {
  return QRectF(-w_ / 2.0 - 6.0, -h_ / 2.0 - 6.0, w_ + 12.0, h_ + 12.0);
}

int NodeItem::keyAtPos(const QPointF& localPos) const {
  if (keys_.empty()) return 0;
  if (!is_btree_ || keys_.size() == 1) {
    return keys_[0];
  }
  double left = -w_ / 2.0;
  double cell_w = w_ / static_cast<double>(keys_.size());
  int idx = static_cast<int>((localPos.x() - left) / cell_w);
  idx = std::clamp(idx, 0, static_cast<int>(keys_.size()) - 1);
  return keys_[idx];
}

void NodeItem::paint(QPainter* painter, const QStyleOptionGraphicsItem*, QWidget*) {
  painter->setRenderHint(QPainter::Antialiasing, true);

  QFont font("Segoe UI", font_size_, QFont::Bold);
  painter->setFont(font);

  QRectF rect(-w_ / 2.0, -h_ / 2.0, w_, h_);

  if (!is_btree_) {
    bool is_sel = !selected_.empty() && selected_[0];

    QColor fill("#ffffff");
    QColor border("#334155");
    QColor text_col("#0f172a");

    if (color_tag_ == "red") {
      fill = QColor("#dc2626");
      border = QColor("#7f1d1d");
      text_col = QColor("#ffffff");
    } else if (color_tag_ == "black") {
      fill = QColor("#1e293b");
      border = QColor("#020617");
      text_col = QColor("#ffffff");
    }

    if (is_sel) {
      painter->setPen(Qt::NoPen);
      painter->setBrush(QColor(37, 99, 235, 65));
      painter->drawEllipse(rect.adjusted(-5, -5, 5, 5));
      border = QColor("#2563eb");
    }

    painter->setPen(QPen(border, is_sel ? 3.0 : 2.0));
    painter->setBrush(fill);
    painter->drawEllipse(rect);

    painter->setPen(text_col);
    painter->drawText(rect, Qt::AlignCenter, QString::number(keys_[0]));
  } else {
    painter->setPen(QPen(QColor("#334155"), 2.0));
    painter->setBrush(QColor("#f8fafc"));
    painter->drawRoundedRect(rect, 8.0, 8.0);

    int n = static_cast<int>(keys_.size());
    double cell_w = w_ / std::max(1, n);

    for (int i = 0; i < n; ++i) {
      QRectF cell(rect.left() + i * cell_w, rect.top(), cell_w, h_);
      bool is_sel = (i < static_cast<int>(selected_.size())) && selected_[i];

      if (is_sel) {
        painter->setPen(Qt::NoPen);
        painter->setBrush(QColor("#dbeafe"));
        painter->drawRoundedRect(cell.adjusted(2, 2, -2, -2), 5.0, 5.0);
      }

      if (i > 0) {
        painter->setPen(QPen(QColor("#cbd5e1"), 1.5));
        painter->drawLine(QPointF(cell.left(), rect.top() + 3), QPointF(cell.left(), rect.bottom() - 3));
      }

      painter->setPen(is_sel ? QColor("#1d4ed8") : QColor("#0f172a"));
      painter->drawText(cell, Qt::AlignCenter, QString::number(keys_[i]));
    }
  }
}

TreeCanvas::TreeCanvas(QWidget* parent)
    : QGraphicsView(parent), scene_(new QGraphicsScene(this)) {
  setScene(scene_);
  setRenderHint(QPainter::Antialiasing, true);
  setBackgroundBrush(QColor("#e2e8f0"));
  setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
  setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
  setTransformationAnchor(QGraphicsView::NoAnchor);
  setResizeAnchor(QGraphicsView::NoAnchor);
  setFocusPolicy(Qt::StrongFocus);
}

void TreeCanvas::renderTree(const TreeManager& manager, LayoutMode mode, std::optional<int> selected_key) {
  scene_->clear();

  std::vector<VisualNode> nodes;
  int root_id = -1;
  bool is_btree = (manager.get_kind() == TreeKind::BTREE);

  switch (manager.get_kind()) {
    case TreeKind::AVL:   root_id = buildVisualAVL(manager.get_avl_root(), 0, nodes); break;
    case TreeKind::RB:    root_id = buildVisualRB(manager.get_rb_root(), 0, nodes); break;
    case TreeKind::SPLAY: root_id = buildVisualSplay(manager.get_splay_root(), 0, nodes); break;
    case TreeKind::TREAP: root_id = buildVisualTreap(manager.get_treap_root(), 0, nodes); break;
    case TreeKind::BTREE: root_id = buildVisualBTree(manager.get_btree_root(), 0, nodes); break;
  }

  if (root_id == -1 || nodes.empty()) {
    auto* text = scene_->addText("Дерево пустое. Вставьте ключ или сгенерируйте случайные вершины.");
    text->setDefaultTextColor(QColor("#64748b"));
    QFont f("Segoe UI", 12);
    text->setFont(f);
    QRectF br = text->boundingRect();
    text->setPos(-br.width() / 2.0, -br.height() / 2.0);
    scene_->setSceneRect(-400, -300, 800, 600);
    return;
  }

  // Единый размер вершин под самый длинный ключ, чтобы числа не вылезали за границы
  int max_digits = 1;
  int max_depth = 0;
  for (const auto& n : nodes) {
    max_depth = std::max(max_depth, n.depth);
    for (int k : n.keys) {
      int len = static_cast<int>(std::to_string(k).size());
      max_digits = std::max(max_digits, len);
    }
  }

  int font_size = std::clamp(14 - std::max(0, max_digits - 4), 9, 13);
  QFont measure_font("Segoe UI", font_size, QFont::Bold);
  QFontMetrics fm(measure_font);
  int max_text_px = fm.horizontalAdvance(QString(max_digits, '8'));

  double uniform_d = std::max(44.0, static_cast<double>(max_text_px) + 22.0);
  double cell_w = std::max(38.0, static_cast<double>(max_text_px) + 18.0);
  double btree_h = 38.0;

  for (auto& n : nodes) {
    if (is_btree) {
      n.w = cell_w * std::max<size_t>(1, n.keys.size());
      n.h = btree_h;
    } else {
      n.w = uniform_d;
      n.h = uniform_d;
    }
  }

  // Горизонтальный зазор исключает касание и наложение соседних вершин
  const double h_gap = 18.0;

  if (mode == LayoutMode::InOrder) {
    double cursor_x = 0.0;
    auto assign_inorder = [&](auto& self, int u) -> void {
      if (u == -1) return;
      if (nodes[u].children.empty()) {
        nodes[u].x = cursor_x + nodes[u].w / 2.0;
        cursor_x += nodes[u].w + h_gap;
        return;
      }
      if (!is_btree) {
        self(self, nodes[u].left);
        nodes[u].x = cursor_x + nodes[u].w / 2.0;
        cursor_x += nodes[u].w + h_gap;
        self(self, nodes[u].right);
      } else {
        for (int cid : nodes[u].children) {
          self(self, cid);
        }
        double first_x = nodes[nodes[u].children.front()].x;
        double last_x = nodes[nodes[u].children.back()].x;
        nodes[u].x = (first_x + last_x) / 2.0;
      }
    };
    assign_inorder(assign_inorder, root_id);
  } else {
    // Баланс ширина/высота: компактная контурная раскладка поддеревьев без наложений
    auto calc_width = [&](auto& self, int u) -> double {
      if (u == -1) return 0.0;
      if (nodes[u].children.empty()) {
        nodes[u].subtree_w = nodes[u].w;
        return nodes[u].subtree_w;
      }
      double sum = 0.0;
      for (size_t i = 0; i < nodes[u].children.size(); ++i) {
        if (i > 0) sum += h_gap;
        sum += self(self, nodes[u].children[i]);
      }
      if (!is_btree && nodes[u].children.size() == 1) sum += nodes[u].w + h_gap;
      nodes[u].subtree_w = std::max(nodes[u].w, sum);
      return nodes[u].subtree_w;
    };

    auto assign_compact = [&](auto& self, int u, double left_edge) -> void {
      if (u == -1) return;
      if (nodes[u].children.empty()) {
        nodes[u].x = left_edge + nodes[u].subtree_w / 2.0;
        return;
      }
      double children_total = 0.0;
      for (size_t i = 0; i < nodes[u].children.size(); ++i) {
        if (i > 0) children_total += h_gap;
        children_total += nodes[nodes[u].children[i]].subtree_w;
      }
      if (!is_btree && nodes[u].children.size() == 1) {
        const int child = nodes[u].children.front();
        const bool left = nodes[u].left != -1;
        self(self, child, left ? left_edge : left_edge + nodes[u].w + h_gap);
        nodes[u].x = left ? left_edge + nodes[u].subtree_w - nodes[u].w / 2.0 : left_edge + nodes[u].w / 2.0;
        return;
      }
      double cur_x = left_edge + (nodes[u].subtree_w - children_total) / 2.0;
      for (int cid : nodes[u].children) {
        self(self, cid, cur_x);
        cur_x += nodes[cid].subtree_w + h_gap;
      }
      nodes[u].x = left_edge + nodes[u].subtree_w / 2.0;
    };

    calc_width(calc_width, root_id);
    assign_compact(assign_compact, root_id, 0.0);
  }

  // Адаптивный вертикальный шаг: сохраняет пропорции между шириной и высотой дерева
  double min_x = 1e18, max_x = -1e18;
  for (const auto& n : nodes) {
    min_x = std::min(min_x, n.x - n.w / 2.0);
    max_x = std::max(max_x, n.x + n.w / 2.0);
  }
  double tree_w = std::max(1.0, max_x - min_x);
  double base_level_h = (mode == LayoutMode::Balanced) ? 84.0 : 96.0;
  double level_h = base_level_h;
  if (max_depth > 0) {
    double proportional_h = (tree_w * 0.62) / max_depth;
    level_h = std::clamp(proportional_h, uniform_d + 24.0, std::max(145.0, uniform_d + 24.0));
  }

  double root_x = nodes[root_id].x;
  for (auto& n : nodes) {
    n.x -= root_x;
    n.y = n.depth * level_h;
  }

  // Отрисовка рёбер (слой 1)
  QPen edge_pen(QColor("#64748b"), 2.0);
  edge_pen.setCapStyle(Qt::RoundCap);
  for (const auto& u : nodes) {
    if (is_btree && !u.children.empty()) {
      double left_edge = u.x - u.w / 2.0;
      double step = u.w / static_cast<double>(u.keys.size());
      for (size_t i = 0; i < u.children.size(); ++i) {
        const auto& ch = nodes[u.children[i]];
        double anchor_x = left_edge + i * step;
        scene_->addLine(anchor_x, u.y + u.h / 2.0, ch.x, ch.y - ch.h / 2.0, edge_pen)->setZValue(1.0);
      }
    } else {
      for (int cid : u.children) {
        const auto& ch = nodes[cid];
        scene_->addLine(u.x, u.y, ch.x, ch.y, edge_pen)->setZValue(1.0);
      }
    }
  }

  // Отрисовка вершин (слой 2)
  for (const auto& u : nodes) {
    std::vector<bool> sel_flags(u.keys.size(), false);
    if (selected_key.has_value()) {
      for (size_t i = 0; i < u.keys.size(); ++i) {
        if (u.keys[i] == *selected_key) sel_flags[i] = true;
      }
    }
    auto* item = new NodeItem(u.keys, sel_flags, u.w, u.h, is_btree, u.color_tag, font_size);
    item->setPos(u.x, u.y);
    scene_->addItem(item);
  }

  QRectF bounds = scene_->itemsBoundingRect().adjusted(-2000, -1000, 2000, 1000);
  scene_->setSceneRect(bounds);
}

void TreeCanvas::fitTree() {
  QRectF items_rect = scene_->itemsBoundingRect();
  if (items_rect.isEmpty()) return;

  items_rect.adjust(-40, -40, 40, 40);
  resetTransform();
  double sx = viewport()->width() / items_rect.width();
  double sy = viewport()->height() / items_rect.height();
  zoom_factor_ = std::clamp(std::min(sx, sy), 0.001, 1.3);
  scale(zoom_factor_, zoom_factor_);
  centerOn(items_rect.center());
  emit zoomChanged(zoom_factor_);
}

void TreeCanvas::wheelEvent(QWheelEvent* event) {
  if (event->angleDelta().y() == 0) { event->ignore(); return; }
#if QT_VERSION >= QT_VERSION_CHECK(5, 14, 0)
  const QPointF mouse_pos = event->position();
#else
  const QPointF mouse_pos = event->posF();
#endif
  const double step = (event->angleDelta().y() > 0) ? 1.12 : (1.0 / 1.12);
  double next_zoom = std::clamp(zoom_factor_ * step, 0.001, 3.5);
  double actual_factor = next_zoom / zoom_factor_;

  QPointF target_scene_pos = mapToScene(mouse_pos.toPoint());
  scale(actual_factor, actual_factor);
  zoom_factor_ = next_zoom;

  QPointF new_viewport_pos = mapFromScene(target_scene_pos);
  QPointF delta = new_viewport_pos - mouse_pos;
  translate(-delta.x() / zoom_factor_, -delta.y() / zoom_factor_);

  emit zoomChanged(zoom_factor_);
  event->accept();
}

void TreeCanvas::mousePressEvent(QMouseEvent* event) {
  if (event->button() == Qt::LeftButton) {
    panning_ = true;
    press_pos_ = event->pos();
    last_pan_pos_ = event->pos();
    setCursor(Qt::ClosedHandCursor);
    event->accept();
    return;
  }
  QGraphicsView::mousePressEvent(event);
}

void TreeCanvas::mouseMoveEvent(QMouseEvent* event) {
  if (panning_) {
    QPoint delta = event->pos() - last_pan_pos_;
    last_pan_pos_ = event->pos();
    translate(delta.x() / zoom_factor_, delta.y() / zoom_factor_);
    event->accept();
    return;
  }
  QGraphicsView::mouseMoveEvent(event);
}

void TreeCanvas::mouseReleaseEvent(QMouseEvent* event) {
  if (event->button() == Qt::LeftButton && panning_) {
    panning_ = false;
    unsetCursor();

    if ((event->pos() - press_pos_).manhattanLength() <= 4) {
      QGraphicsItem* clicked = itemAt(event->pos());
      auto* node_item = dynamic_cast<NodeItem*>(clicked);
      if (node_item) {
        QPointF local = node_item->mapFromScene(mapToScene(event->pos()));
        emit keyClicked(node_item->keyAtPos(local));
      } else {
        emit keyClicked(std::nullopt);
      }
    }
    event->accept();
    return;
  }
  QGraphicsView::mouseReleaseEvent(event);
}

void TreeCanvas::keyPressEvent(QKeyEvent* event) {
  const double pan_step = 45.0 / zoom_factor_;
  switch (event->key()) {
    case Qt::Key_Left:  translate(pan_step, 0); break;
    case Qt::Key_Right: translate(-pan_step, 0); break;
    case Qt::Key_Up:    translate(0, pan_step); break;
    case Qt::Key_Down:  translate(0, -pan_step); break;
    default: QGraphicsView::keyPressEvent(event); return;
  }
  event->accept();
}