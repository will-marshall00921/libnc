// libnc -- src\ncutil\viewmanager.drawnprogram.cpp
// Author: Will Marshall
// Created: 12/11/2026, 6:41:15 PM

#include "viewmanager.hpp"

#include <cmath>
#include <QtGui/QPen>
#include <QtWidgets/QGraphicsScene>

namespace {
  constexpr double PI = 3.14159265358979323846;
  constexpr double TAU = (2*PI);
}

ViewManager::DrawnProgram::DrawnProgram() : rapid_item { nullptr }
                                          , cut_item { nullptr }
                                          , rapid_path()
                                          , cut_path()
                                          , bounds(-10.0, -10.0, 20.0, 20.0)
                                          , rapid_color(ViewManager::DrawnProgram::default_rapid_color)
                                          , cut_color(ViewManager::DrawnProgram::default_cut_color) 
                                          {}

void ViewManager::DrawnProgram::append_arc(
  std::size_t block_index,
  nc::Code code,
  double x0, double y0, double z0,
  double x1, double y1, double z1,
  double i_off, double j_off, double r_val,
  bool has_r,
  bool active_cut,
  int segments_per_circle
) {
  double cx = (x0 + i_off);
  double cy = (y0 + j_off);
  double radius = std::hypot(-i_off, -j_off);
  if (has_r && (std::abs(radius) < 1e-9)) {
    const double dx = x1 - x0;
    const double dy = y1 - y0;
    const double chord = std::hypot(dx, dy);
    if (chord > 1e-9) {
      const double abs_r = std::abs(r_val);
      const double h_sq = ((abs_r * abs_r) - ((chord * chord) * 0.25));
      const double h = (h_sq > 0.0) ? (std::sqrt(h_sq)) : (0.0);
      const double mid_x = ((x0 + x1) * 0.5);
      const double mid_y = ((y0 + y1) * 0.5);
      const double nx = (-dy / chord);
      const double ny = (dx / chord);
      const double sign = ((code == nc::Code::G2) == (r_val >= 0.0))
        ? (1.0)
        : (-1.0);
      cx = (mid_x + (sign * h * nx));
      cy = (mid_y + (sign * h * ny));
      radius = abs_r;
    }
  }
  QPainterPath& target = (active_cut) ? (cut_path) : (rapid_path);
  if (radius < 1e-9) {
    const MoveSpan span{
      block_index,
      code,
      QPointF(x0, y0),
      QPointF(x1, y1),
      z0,
      z1,
      active_cut
    };
    add_move(span);
    return;
  }
  const double start_angle = std::atan2(y0 - cy, x0 - cx);
  double end_angle = std::atan2(y1 - cy, x1 - cx);
  double sweep = (end_angle - start_angle);
  if (code == nc::Code::G3) {
    if (sweep <= 0.0) {
      sweep += ::TAU;
    }
    if ((std::hypot(x1 - x0, y1 - y0) < 1e-9) && (std::abs(sweep) < 1e-9)) {
      sweep = ::TAU;
    }
  }
  const int steps = (segments_per_circle > 4) ? (segments_per_circle) : 16; // NOTE: If you try to make a triangle or line you get a circle
  const int n_seg = static_cast<int>(
    std::ceil(
      (std::abs(sweep) / TAU) * static_cast<double>(steps)
    )
  );
  const int count = (n_seg > 1) ? (n_seg) : (1); // NOTE: Ensures a positive, non-zero segment count
  double prev_x = x0;
  double prev_y = y0;
  double prev_z = z0;
  for (int i = 1 ; i <= count ; ++i) {
    const double t = (static_cast<double>(i) / static_cast<double>(count));
    const double ang = (start_angle + sweep * t);
    const double next_x = (i == count) ? (x1) : (cx + (radius * std::cos(ang)));
    const double next_y = (i == count) ? (y1) : (cy + (radius * std::sin(ang)));
    const double next_z = (z0 + ((z1 - z0) * t));
    const MoveSpan span{
      block_index,
      code,
      QPointF(prev_x, prev_y),
      QPointF(next_x, next_y),
      prev_z,
      next_z,
      active_cut
    };
    add_move(span);
    prev_x = next_x;
    prev_y = next_y;
    prev_z = next_z;
  }
}

void ViewManager::DrawnProgram::detach_scene_items(QGraphicsView* view) noexcept {
  QGraphicsScene* sc = (view != nullptr) ? (view->scene()) : (nullptr);
  if (sc != nullptr) {
    if (rapid_item != nullptr) { sc->removeItem(rapid_item); }
    if (cut_item != nullptr) { sc->removeItem(cut_item); }
  }
  if (rapid_item != nullptr) {
    delete rapid_item;
    rapid_item = nullptr;
  }
  if (cut_item != nullptr) {
    delete cut_item;
    cut_item = nullptr;
  }
}

void ViewManager::DrawnProgram::sync_scene_items(QGraphicsView* view) {
  if (view == nullptr) {
    return;
  }
  QGraphicsScene* sc = view->scene();
  if (sc == nullptr) {
    sc = new QGraphicsScene(view);
    view->setScene(sc);
  }
  QPen rapid_pen(rapid_color, 0.0);
  rapid_pen.setStyle(Qt::DashLine);
  if (rapid_item == nullptr) {
    rapid_pen.setStyle(Qt::DashLine);
    rapid_item = sc->addPath(rapid_path, rapid_pen);
    rapid_item->setZValue(0.0);
  } else {
    if (rapid_item->scene() != sc) {
      sc->addItem(rapid_item);
    }
    rapid_item->setPen(rapid_pen);
    rapid_item->setPath(rapid_path);
  }
  QPen cut_pen(cut_color, 0.0);
  if (cut_item == nullptr) {
    cut_item = sc->addPath(cut_path, cut_pen);
    cut_item->setZValue(1.0);
  } else {
    if (cut_item->scene() != sc) {
      sc->addItem(cut_item);
    }
    cut_item->setPen(cut_pen);
    cut_item->setPath(cut_path);
  }
  // sc->setSceneRect(bounds);
  QRectF scene_bounds = sc->sceneRect();
  sc->setSceneRect(bounds.united(scene_bounds));
}

void ViewManager::DrawnProgram::add_move(const ViewManager::MoveSpan& move) {
  QPainterPath& target = (move.active_cut) ? (cut_path) : (rapid_path);
  // NOTE: Qt flips scene coordinates
  const QPointF& start_pos = move.start_xy;
  const QPointF& end_pos = move.end_xy;
  target.moveTo(start_pos.x(), -start_pos.y());
  target.lineTo(end_pos.x(), -end_pos.y());
  moves.push_back(move);
}