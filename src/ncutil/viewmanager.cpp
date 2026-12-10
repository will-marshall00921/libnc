// libnc -- src\ncutil\viewmanager.cpp
// Author: Will Marshall
// Created: 12/9/2026, 9:24:13 PM

#include "viewmanager.hpp"

#include <QtGui/QPen>
#include <QtWidgets/QGraphicsScene>

#include <cmath>

#include <nc/machine_state.hpp>

namespace {
  constexpr double PI = 3.14159265358979323846;
  constexpr double TAU = (2*PI);
}

double ViewManager::find_param(
  const nc::Block& b,
  nc::Param p,
  double fallback_value
) noexcept {
  const nc::ParamMap& block_params = b.params();
  const auto param_it = block_params.find(p);
  if (param_it == block_params.end()) { return fallback_value; }
  return param_it->second;
}

void ViewManager::append_arc(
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
  QPainterPath& target = (active_cut) ? (m_cut_path) : (m_rapid_path);
  if (radius < 1e-9) {
    // NOTE: Qt flips scene coordinates
    target.moveTo(x0, -y0);
    target.lineTo(x1, -y1);
    m_moves.push_back(
      MoveSpan{
        block_index,
        code,
        QPointF(x0, y0),
        QPointF(x1, y1),
        z0,
        z1,
        active_cut
      }
    );
    return;
  }
  const double start_angle = std::atan2(-j_off, -i_off);
  double end_angle = std::atan2(y1 - cy, x1 - cx);
  double sweep = (end_angle - start_angle);
  if (code == nc::Code::G2) {
    if (sweep >= 0.0) {
      sweep -= ::TAU;
    }
    if ((std::hypot(x1 - x0, y1 - y0) < 1e-9) && (std::abs(sweep) < 1e-9)) {
      sweep = -::TAU;
    }
  } else {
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
    // NOTE: Qt flips scene coordinates
    target.moveTo(prev_x, -prev_y);
    target.lineTo(next_x, -next_y);
    m_moves.push_back(
      MoveSpan{
        block_index,
        code,
        QPointF(prev_x, prev_y),
        QPointF(next_x, next_y),
        prev_z,
        next_z,
        active_cut
      }
    );
    prev_x = next_x;
    prev_y = next_y;
    prev_z = next_z;
  }
}

void ViewManager::detach_scene_items() noexcept {
  QGraphicsScene* sc = (m_view != nullptr) ? m_view->scene() : nullptr;
  if (sc != nullptr) {
    if (m_rapid_item != nullptr) { sc->removeItem(m_rapid_item); }
    if (m_cut_item != nullptr) { sc->removeItem(m_cut_item); }
  }
  delete m_rapid_item;
  m_rapid_item = nullptr;
  delete m_cut_item;
  m_cut_item = nullptr;
}

void ViewManager::sync_scene_items() {
  if (m_view == nullptr) {
    return;
  }
  QGraphicsScene* sc = m_view->scene();
  if (sc == nullptr) {
    sc = new QGraphicsScene(m_view);
    m_view->setScene(sc);
  }
  if (m_rapid_item == nullptr) {
    QPen rapid_pen(m_rapid_color, 0.0);
    rapid_pen.setStyle(Qt::DashLine);
    m_rapid_item = sc->addPath(m_rapid_path, rapid_pen);
    m_rapid_item->setZValue(0.0);
  } else {
    if (m_rapid_item->scene() != sc) {
      sc->addItem(m_rapid_item);
    }
    m_rapid_item->setPath(m_rapid_path);
  }
  if (m_cut_item == nullptr) {
    QPen cut_pen(m_cut_color, 0.0);
    m_cut_item = sc->addPath(m_cut_path, cut_pen);
    m_cut_item->setZValue(1.0);
  } else {
    if (m_cut_item->scene() != sc) {
      sc->addItem(m_cut_item);
    }
    m_cut_item->setPath(m_cut_path);
  }
  sc->setSceneRect(m_bounds);
}

void ViewManager::onViewDestroyed(QObject* object) noexcept {
  if (object == m_view) {
    m_view = nullptr;
    m_rapid_item = nullptr;
    m_cut_item = nullptr;
  }
}

ViewManager::ViewManager() : QObject(nullptr)
                           , m_view { nullptr }
                           , m_rapid_item { nullptr }
                           , m_cut_item { nullptr }
                           , m_rapid_path()
                           , m_cut_path()
                           , m_bounds(-10.0, -10.0, 20.0, 20.0)
                           , m_moves()
                           , m_rapid_color(180, 90, 40)
                           , m_cut_color(30, 120, 120) 
                           , m_thread { nullptr } {
  // NOTE: Disabling the multithreaded drawing, its just broken...
  // moveToThread(m_thread);
  // m_thread->start();
}

ViewManager::ViewManager(QGraphicsView* view) : ViewManager() {
  assignView(view);
}

ViewManager::~ViewManager() noexcept {
  detach_scene_items();
  if (m_thread->isRunning()) {
    m_thread->quit();
    m_thread->wait();
    delete m_thread;
  }
}

void ViewManager::assignView(QGraphicsView* view) {
  if (m_view == view) {
    return;
  }
  if (m_view != nullptr) {
    disconnect(
      m_view,
      &QObject::destroyed,
      this,
      &onViewDestroyed
    );
    detach_scene_items();
  }
  m_view = view;
  if (m_view != nullptr) {
    connect(
      m_view,
      &QObject::destroyed,
      this,
      &onViewDestroyed
    );
    sync_scene_items();
  }
}

// NOTE: Currently can only load one at a time
// NOTE: Currently assumes everything is XY plane
void ViewManager::loadProgram(QString friendly_name, QString, const nc::Program& program) {
  m_moves.clear();
  m_rapid_path = QPainterPath();
  m_cut_path = QPainterPath();
  nc::MachineState state;
  state.disable_warnings();
  for (std::size_t i = 0 ; i < program.size() ; ++i) {
    const nc::Block& block = program[i];
    const double x0 = state.x();
    const double y0 = state.y();
    const double z0 = state.z();
    const double i_off = find_param(block, nc::Param::I, 0.0);
    const double j_off = find_param(block, nc::Param::J, 0.0);
    const nc::ParamMap& block_params = block.params();
    const auto r_it = block_params.find(nc::Param::R);
    const bool has_r = (r_it != block_params.end());
    const double r_val = (has_r) ? (r_it->second) : (0.0);
    state << block;
    const double x1 = state.x();
    const double y1 = state.y();
    const double z1 = state.z();
    const nc::Code& block_code = block.code();
    const bool spindle_on = (state.spindle_status() != nc::MachineState::SPINDLE_DISABLED);
    if (block_code == nc::Code::G0) {
      // NOTE: Qt flips scene coordinates
      m_rapid_path.moveTo(x0, -y0);
      m_rapid_path.lineTo(x1, -y1);
      m_moves.push_back(
        MoveSpan{
          i,
          block_code,
          QPointF(x0, y0),
          QPointF(x1, y1),
          z0,
          z1,
          false
        }
      );
    } else if (block_code == nc::Code::G1) {
      QPainterPath& target = (spindle_on) ? (m_cut_path) : (m_rapid_path);
      // NOTE: Qt flips scene coordinates
      target.moveTo(x0, -y0);
      target.lineTo(x1, -y1);
      m_moves.push_back(
        MoveSpan{
          i,
          block_code,
          QPointF(x0, y0),
          QPointF(x1, y1),
          z0,
          z1,
          spindle_on
        }
      );
    } else if ((block_code == nc::Code::G2) || (block_code == nc::Code::G3)) {
      append_arc(
        i,
        block_code,
        x0, y0, z0,
        x1, y1, z1,
        i_off,
        j_off,
        r_val,
        has_r,
        spindle_on,
        64 // NOTE: Hardcoding segments_per_circle to 64 for now
        // TODO: Make segments_per_circle a setting
      );
    }
  }
  QRectF b = m_rapid_path.boundingRect().united(
    m_cut_path.boundingRect()
  );
  if (b.isNull() || (!b.isValid())) {
    m_bounds = QRectF(-10.0, -10.0, 20.0, 20.0);
  } else {
    // NOTE: Completely arbitrary padding here...
    const double pad_x = (b.width() > 0.0)
      ? (b.width() * 0.05)
      : (5.0);
    const double pad_y = (b.height() > 0.0)
      ? (b.height() * 0.05)
      : (5.0);
    b.adjust(-pad_x, -pad_y, pad_x, pad_y);
    m_bounds = b;
  }
  fitView();
  sync_scene_items();
}

void ViewManager::clearProgram() {
  m_moves.clear();
  m_rapid_path = QPainterPath();
  m_cut_path = QPainterPath();
  m_bounds = QRectF(-10.0, -10.0, 20.0, 20.0);
  sync_scene_items();
}

void ViewManager::fitView() {
  if ((m_view != nullptr) && m_bounds.isValid() && (!m_bounds.isEmpty())) {
    m_view->fitInView(m_bounds, Qt::KeepAspectRatio);
  }
}