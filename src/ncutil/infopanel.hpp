// libnc -- src\ncutil\infopanel.hpp
// Author: Will Marshall
// Created: 12/12/2026, 9:58:14 PM

#ifndef INFOPANEL_HPP
#define INFOPANEL_HPP

#include "inspectorvalue.hpp"
#include "colorselector.hpp"

#include <cstddef>

#include <QtCore/QList>
#include <QtWidgets/QFrame>

class InfoPanel : public QFrame {
  Q_OBJECT

  QList<InspectorValue*> m_items;
  std::size_t m_item_count;

  ColorSelector* m_rapid_color_selector;
  ColorSelector* m_cut_color_selector;
  
  public:
    InfoPanel(QWidget* parent);

    ~InfoPanel() noexcept;

    inline std::size_t valueCount() const noexcept { return m_items.size(); }

    InspectorValue* inspectorValue(std::size_t index) noexcept;

    void removeInspectorValue(std::size_t index) noexcept;

  signals:
    void rapidColorChanged(int r, int g, int b);
    void cutColorChanged(int r, int g, int b);

  public slots:
    void addInspectorValue(const QString& name, QVariant x);
};

#endif // INFOPANEL_HPP