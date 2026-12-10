// libnc -- src\ncutil\viewmanager.hpp
// Author: Will Marshall
// Created: 12/9/2026, 9:03:00 PM

#ifndef VIEWMANAGER_HPP
#define VIEWMANAGER_HPP

#include <QtCore/QObject>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QGraphicsPathItem>
#include <QtGui/QPainterPath>
#include <QtCore/QRectF>
#include <QtCore/QPointF>
#include <QtCore/QThread>

#include <cstddef>
#include <vector>

#include <nc/code.hpp>
#include <nc/param.hpp>
#include <nc/block.hpp>
#include <nc/utility.hpp>

class ViewManager : public QObject {
  Q_OBJECT

  public:
    struct MoveSpan {
      std::size_t block_index;
      nc::Code code_type;
      QPointF start_xy;
      QPointF end_xy;
      double z_start;
      double z_end;
      bool active_cut;
    };

  QGraphicsView* m_view;
  QGraphicsPathItem* m_rapid_item;
  QGraphicsPathItem* m_cut_item;
  QPainterPath m_rapid_path;
  QPainterPath m_cut_path;
  QRectF m_bounds;
  std::vector<MoveSpan> m_moves;
  QColor m_rapid_color;
  QColor m_cut_color;
  QThread* m_thread;

  static double find_param(
    const nc::Block& b,
    nc::Param p,
    double fallback_value
  ) noexcept;

  void append_arc(
    std::size_t block_index,
    nc::Code code,
    double x0, double y0, double z0,
    double x1, double y1, double z1,
    double i_off, double j_off, double r_val,
    bool has_r,
    bool active_cut,
    int segments_per_circle
  );

  void detach_scene_items() noexcept;
  void sync_scene_items();

  private slots:
    void onViewDestroyed(QObject* object) noexcept;

  public:
    explicit ViewManager();
    explicit ViewManager(QGraphicsView* view);
    virtual ~ViewManager() noexcept override;

    inline QGraphicsView* view() const noexcept { return m_view; }
    inline const std::vector<MoveSpan>& moves() const noexcept { return m_moves; }
    inline const QRectF& bounds() const noexcept { return m_bounds; }

    void assignView(QGraphicsView* view);
    
    void loadProgram(QString friendly_name, QString, const nc::Program& program);

    void clearProgram();

    void fitView();

  signals:
    void statusMessage(QString msg, int timeout);
};

#endif // VIEWMANAGER_HPP