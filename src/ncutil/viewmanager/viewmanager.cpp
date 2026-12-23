// libnc -- src\ncutil\viewmanager.cpp
// Author: Will Marshall
// Created: 12/9/2026, 9:24:13 PM

#include "viewmanager.hpp"

#include <QtGui/QWheelEvent>

#include <nc/machine_state.hpp>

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

void ViewManager::onViewDestroyed(QObject* object) noexcept {
  if (object == m_view) {
    m_view = nullptr;
    for (auto [key, value] : m_drawn_programs.asKeyValueRange()) {
      value.rapid_item = nullptr;
      value.cut_item = nullptr;
    }
  }
}

ViewManager::ViewManager() : QObject(nullptr)
                           , m_view { nullptr }
                           , m_thread { nullptr } {
  // NOTE: Disabling the multithreaded drawing, its just broken...
  // moveToThread(m_thread);
  // m_thread->start();
}

ViewManager::ViewManager(QGraphicsView* view) : ViewManager() {
  assignView(view);
}

ViewManager::~ViewManager() noexcept {
  if (m_view != nullptr) {
    for (auto [key, value] : m_drawn_programs.asKeyValueRange()) {
      value.detach_scene_items(m_view);
    }
    m_view->viewport()->removeEventFilter(this);
  }
  // NOTE: Multithreading is disabled so this is unnecessary
  // if (m_thread->isRunning()) {
  //   m_thread->quit();
  //   m_thread->wait();
  //   delete m_thread;
  // }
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
    for (auto [key, value] : m_drawn_programs.asKeyValueRange()) {
      value.detach_scene_items(m_view);
    }
  }
  m_view = view;
  if (m_view != nullptr) {
    connect(
      m_view,
      &QObject::destroyed,
      this,
      &onViewDestroyed
    );
    m_view->viewport()->installEventFilter(this);
    for (auto [key, value] : m_drawn_programs.asKeyValueRange()) {
      value.sync_scene_items(m_view);
    }
  }
}

// NOTE: Currently assumes everything is XY plane
void ViewManager::loadProgram(QString friendly_name, QString, const nc::Program& program) {
  QString message("Loading paths for '");
  message.append(friendly_name).append("' (")
  .append(QString::number(program.size()))
  .append(" lines)...");
  emit consoleMessage(message);
  DrawnProgram* drawn_program = nullptr;
  auto prog_it = m_drawn_programs.find(friendly_name);
  if (prog_it != m_drawn_programs.end()) {
    message = "Path entries already exist for '";
    message.append(friendly_name).append("' and will be overwritten!");
    emit consoleMessage(message);
    DrawnProgram& existing_prog = *prog_it;
    existing_prog.moves.clear();
    existing_prog.rapid_path = QPainterPath();
    existing_prog.cut_path = QPainterPath();
    drawn_program = &existing_prog;
  } else {
    // NOTE: Since the map doesn't contain the key, this will actually just default construct a DrawnProgram
    drawn_program = &m_drawn_programs[friendly_name];
  }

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
    const double r_val = (has_r) ? (static_cast<double>(r_it->second)) : (0.0);
    state << block;
    const double x1 = state.x();
    const double y1 = state.y();
    const double z1 = state.z();
    const nc::Code& block_code = block.code();
    const bool spindle_on = (state.spindle_status() != nc::MachineState::SPINDLE_DISABLED);
    if ((block_code == nc::Code::G0) || (block_code == nc::Code::G1)) {
      const MoveSpan span{
        i,
        block_code,
        QPointF(x0, y0),
        QPointF(x1, y1),
        z0,
        z1,
        spindle_on
      };
      drawn_program->add_move(span);
    } else if ((block_code == nc::Code::G2) || (block_code == nc::Code::G3)) {
      drawn_program->append_arc(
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
  message = "Paths parsed successfully! Fitting view and drawing...";
  emit consoleMessage(message);
  QRectF b = drawn_program->rapid_path.boundingRect().united(
    drawn_program->cut_path.boundingRect()
  );
  if (b.isNull() || (!b.isValid())) {
    drawn_program->bounds = QRectF(-10.0, -10.0, 20.0, 20.0);
  } else {
    // NOTE: Pad to 2x necessary Rect
    const double pad_x = (b.width() > 0.0)
      ? (b.width() * 1.0)
      : (5.0);
    const double pad_y = (b.height() > 0.0)
      ? (b.height() * 1.0)
      : (5.0);
    b.adjust(-pad_x, -pad_y, pad_x, pad_y);
    drawn_program->bounds = b;
  }
  drawn_program->sync_scene_items(m_view);
  fitView();
}

void ViewManager::clearProgram(const QString& friendly_name) {
  auto prog_it = m_drawn_programs.find(friendly_name);
  if (prog_it == m_drawn_programs.end()) { return; }
  QString message("Clearing paths for program '");
  message.append(friendly_name).append("'!");
  emit consoleMessage(message);
  DrawnProgram& prog = (*prog_it);
  prog.moves.clear();
  prog.rapid_path = QPainterPath();
  prog.cut_path = QPainterPath();
  prog.bounds = QRectF(-10.0, -10.0, 20.0, 20.0);
  prog.sync_scene_items(m_view);
}

void ViewManager::closeProgram(const QString& friendly_name) {
  auto prog_it = m_drawn_programs.find(friendly_name);
  if (prog_it == m_drawn_programs.end()) { return; }
  QString message("Deleting paths for program '");
  message.append(friendly_name).append("'!");
  emit consoleMessage(message);
  DrawnProgram& prog = (*prog_it);
  prog.detach_scene_items(m_view);
  m_drawn_programs.erase(prog_it);
}

void ViewManager::fitView() {
  QRectF total_bounds = QRectF(-10.0, -10.0, 20.0, 20.0);
  for (const auto& [name, prog] : m_drawn_programs.asKeyValueRange()) {
    total_bounds = total_bounds.united(prog.bounds);
  }
  if ((m_view != nullptr) && total_bounds.isValid() && (!total_bounds.isEmpty())) {
    m_view->fitInView(total_bounds, Qt::KeepAspectRatio);
  }
}

bool ViewManager::eventFilter(QObject* watched, QEvent* event) {
  if (
    (m_view != nullptr)
    && (watched == m_view->viewport())
    && (event->type() == QEvent::Wheel)
  ) {
    auto* wheel = static_cast<QWheelEvent*>(event);
    const int delta_y = wheel->angleDelta().y();
    if (delta_y != 0) {
      // MAGIC: arbitrary 1.15
      const double step = 1.15; // NOTE: Arbitrary step here...
      double factor = (delta_y > 0) ? (step) : (1.0 / step);
      changeZoom(factor);
      return true;
    }
  }
  return QObject::eventFilter(watched, event);
}

void ViewManager::changeZoom(double factor) {
  static constexpr double min_scale = 0.05;
  static constexpr double max_scale = 200.0;
  const double current_scale = m_view->transform().m11();
  const double next_scale = (current_scale * factor);
  if (next_scale < min_scale) {
    factor = (min_scale / current_scale);
  } else if (next_scale > max_scale) {
    factor = (max_scale / current_scale);
  }
  if (std::abs(factor - 1.0) > 1e-9) {
    m_view->scale(factor, factor);
  }
}

void ViewManager::zoomInStep() {
  // MAGIC: arbitrary, 1.15
  changeZoom(1.15);
}

void ViewManager::zoomOutStep() {
  // MAGIC: 1/1.15
  changeZoom(0.8695652173913044);
}

void ViewManager::updateRapidColor(
  const QString& friendly_name, const QColor& color
) {
  auto prog_it = m_drawn_programs.find(friendly_name);
  if (prog_it == m_drawn_programs.end()) { return; }
  prog_it->rapid_color = color;
  prog_it->sync_scene_items(m_view);
}

void ViewManager::updateCutColor(
  const QString& friendly_name, const QColor& color
) {
  auto prog_it = m_drawn_programs.find(friendly_name);
  if (prog_it == m_drawn_programs.end()) { return; }
  prog_it->cut_color = color;
  prog_it->sync_scene_items(m_view);
}