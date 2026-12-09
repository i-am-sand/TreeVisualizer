#pragma once

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsObject>
#include <optional>
#include <vector>
#include "TreeManager.h"

enum class LayoutMode {
  Balanced,
  InOrder
};

class NodeItem : public QGraphicsItem {
public:
  NodeItem(const std::vector<int>& keys,
           const std::vector<bool>& selected_flags,
           double width,
           double height,
           bool is_btree,
           const QString& color_tag,
           int font_size);

  QRectF boundingRect() const override;
  void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

  int keyAtPos(const QPointF& localPos) const;

private:
  std::vector<int> keys_;
  std::vector<bool> selected_;
  double w_;
  double h_;
  bool is_btree_;
  QString color_tag_;
  int font_size_;
};

class TreeCanvas : public QGraphicsView {
  Q_OBJECT
public:
  explicit TreeCanvas(QWidget* parent = nullptr);

  void renderTree(const TreeManager& manager, LayoutMode mode, std::optional<int> selected_key);
  void fitTree();
  double currentZoom() const { return zoom_factor_; }

signals:
  void keyClicked(std::optional<int> key);
  void zoomChanged(double zoom);

protected:
  void wheelEvent(QWheelEvent* event) override;
  void mousePressEvent(QMouseEvent* event) override;
  void mouseMoveEvent(QMouseEvent* event) override;
  void mouseReleaseEvent(QMouseEvent* event) override;
  void keyPressEvent(QKeyEvent* event) override;

private:
  QGraphicsScene* scene_;
  double zoom_factor_ = 1.0;
  bool panning_ = false;
  QPoint last_pan_pos_;
  QPoint press_pos_;
};