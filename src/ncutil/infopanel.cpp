// libnc -- src\ncutil\infopanel.cpp
// Author: Will Marshall
// Created: 12/12/2026, 10:07:50 PM

#include "infopanel.hpp"

#include <QtWidgets/QVBoxLayout>

InfoPanel::InfoPanel(QWidget* parent) : QFrame(parent)
                                      , m_items() {
  QVBoxLayout* layout = new QVBoxLayout(this);
  setSizePolicy(
    QSizePolicy(QSizePolicy::Preferred, QSizePolicy::Maximum)
  );
  setFrameShape(QFrame::Shape::Panel);
  if (layout->objectName().isEmpty()) {
    layout->setObjectName("infoPanelLayout");
  }
  setLayout(layout);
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