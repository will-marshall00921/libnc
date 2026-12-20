// libnc -- src\ncutil\infopanel.cpp
// Author: Will Marshall
// Created: 12/12/2026, 10:07:50 PM

#include "infopanel.hpp"
#include "viewmanager.hpp"

#include <QtWidgets/QVBoxLayout>

InfoPanel::InfoPanel(QWidget* parent) : QFrame(parent)
                                      , m_items() 
                                      , m_item_count { 0 } 
                                      , m_rapid_color_selector { nullptr }
                                      , m_cut_color_selector { nullptr } { 
  QVBoxLayout* layout = new QVBoxLayout(this);
  setSizePolicy(
    QSizePolicy(QSizePolicy::Preferred, QSizePolicy::Maximum)
  );
  setFrameShape(QFrame::Shape::Panel);
  if (layout->objectName().isEmpty()) {
    layout->setObjectName("infoPanelLayout");
  }
  setLayout(layout);
  const QColor initial_rapid_color = ViewManager::DrawnProgram::default_rapid_color;
  m_rapid_color_selector = new ColorSelector(
    "Rapids",
    initial_rapid_color.red(), 
    initial_rapid_color.green(), 
    initial_rapid_color.blue(), 
    this
  );
  const QColor initial_cut_color = ViewManager::DrawnProgram::default_cut_color;
  m_cut_color_selector = new ColorSelector(
    "Cuts",
    initial_cut_color.red(),
    initial_cut_color.green(),
    initial_cut_color.blue(),
    this
  );
  layout->addWidget(m_rapid_color_selector);
  layout->addWidget(m_cut_color_selector);
  connect(
    m_rapid_color_selector,
    &ColorSelector::colorChanged,
    this,
    &rapidColorChanged
  );
  connect(
    m_cut_color_selector,
    &ColorSelector::colorChanged,
    this,
    &cutColorChanged
  );
}

InfoPanel::~InfoPanel() noexcept {
  for (InspectorValue*& item : m_items) {
    if (item != nullptr) {
      delete item;
      item = nullptr;
    }
  }
}

InspectorValue* InfoPanel::inspectorValue(std::size_t index) noexcept {
  if (index >= m_items.size()) { return nullptr; }
  return m_items[index];
}

void InfoPanel::removeInspectorValue(std::size_t index) noexcept {
  if (index >= m_items.size()) { return; }
  InspectorValue* removed_item = m_items.takeAt(index);
  QVBoxLayout* infoPanelLayout = static_cast<QVBoxLayout*>(layout());
  QLayoutItem* removed_ui_item = infoPanelLayout->takeAt(index);
  if (removed_ui_item != nullptr) { delete removed_ui_item; }
  if (removed_item != nullptr) { delete removed_item; }
  if ((m_items.size() * 2) < m_items.capacity()) {
    m_items.squeeze();
  }
}

void InfoPanel::addInspectorValue(const QString& name, QVariant x) {
  InspectorValue* item = new InspectorValue(this);
  item->setParameterName(name);
  item->setParameterValue(x);
  QVBoxLayout* infoPanelLayout = static_cast<QVBoxLayout*>(layout());
  infoPanelLayout->addWidget(item);
  m_items.push_back(item);
}