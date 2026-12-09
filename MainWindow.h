#pragma once

#include <QMainWindow>
#include <QTabBar>
#include <QLineEdit>
#include <QSpinBox>
#include <QPushButton>
#include <QComboBox>
#include <QLabel>
#include <optional>
#include "TreeManager.h"
#include "TreeCanvas.h"

class MainWindow : public QMainWindow {
  Q_OBJECT
public:
  explicit MainWindow(QWidget* parent = nullptr);

private slots:
  void onTabChanged(int index);
  void onInsertClicked();
  void onRandomClicked();
  void onDeleteClicked();
  void onClearClicked();
  void onLayoutChanged(int index);
  void onKeySelected(std::optional<int> key);
  void onBTreeTChanged(int new_t);

private:
  void refreshView(bool fit_camera = false);
  void updateStatusBar();

  TreeManager manager_;
  std::optional<int> selected_key_;

  QTabBar* tab_bar_;
  QLineEdit* key_input_;
  QPushButton* insert_btn_;
  QSpinBox* random_spin_;
  QPushButton* random_btn_;
  QPushButton* delete_btn_;
  QPushButton* clear_btn_;
  QComboBox* layout_combo_;
  QPushButton* fit_btn_;

  TreeCanvas* canvas_;
  QLabel* status_selected_;
  QLabel* status_count_;
  QLabel* status_zoom_;
  QSpinBox* btree_t_spin_;
};