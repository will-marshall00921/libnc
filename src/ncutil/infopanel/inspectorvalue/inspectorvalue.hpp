// libnc -- src\ncutil\inspectorvalue.hpp
// Author: Will Marshall
// Created: 12/12/2026, 7:44:38 PM

#include <QtCore/QString>
#include <QtCore/QVariant>
#include <QtWidgets/QWidget>

namespace Ui {
  class InspectorValue;
}

class InspectorValue : public QWidget {
  Q_OBJECT

  Ui::InspectorValue* ui;

  QString m_parameter_name;
  QVariant m_value;

  public:
    InspectorValue(QWidget* parent = nullptr);

    ~InspectorValue() noexcept;

    inline const QString& parameterName() const noexcept { return m_parameter_name; }
    inline const QVariant& parameterValue() const noexcept { return m_value; }

  public slots:
    void setParameterName(const QString& name);
    void setParameterValue(QVariant x);
};