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
#include <QtCore/QEvent>
#include <QtCore/QMap>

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

    struct DrawnProgram {
      QGraphicsPathItem* rapid_item;
      QGraphicsPathItem* cut_item;
      QPainterPath rapid_path;
      QPainterPath cut_path;
      QRectF bounds;
      std::vector<MoveSpan> moves;
      QColor rapid_color;
      QColor cut_color;

      static constexpr QColor default_rapid_color = QColor(180, 90, 40);
      static constexpr QColor default_cut_color = QColor(30, 120, 210);

      DrawnProgram();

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

      void detach_scene_items(QGraphicsView* view) noexcept;

      void sync_scene_items(QGraphicsView* view);

      void add_move(const MoveSpan& move);
    };

  private:
    QGraphicsView* m_view;
    QMap<QString, DrawnProgram> m_drawn_programs;
    QThread* m_thread;

    static double find_param(
      const nc::Block& b,
      nc::Param p,
      double fallback_value
    ) noexcept;

  private slots:
    void onViewDestroyed(QObject* object) noexcept;

  public:
    explicit ViewManager();
    explicit ViewManager(QGraphicsView* view);
    virtual ~ViewManager() noexcept override;

    inline QGraphicsView* view() const noexcept { return m_view; }

    void assignView(QGraphicsView* view);
    
    void loadProgram(QString friendly_name, QString, const nc::Program& program);

    void clearProgram(const QString& friendly_name);

    void closeProgram(const QString& friendly_name);

    void fitView();

    virtual bool eventFilter(QObject* watched, QEvent* event) override;

    void changeZoom(double factor);
    void zoomInStep();
    void zoomOutStep();

  public slots:
    void updateRapidColor(const QString& friendly_name, const QColor& color);
    void updateCutColor(const QString& friendly_name, const QColor& color);

  signals:
    void statusMessage(QString msg, int timeout);
    void consoleMessage(QString message);
};

#endif // VIEWMANAGER_HPP