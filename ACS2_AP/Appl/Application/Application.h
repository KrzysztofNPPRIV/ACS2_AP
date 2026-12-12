#ifndef APPLICATION_H
#define APPLICATION_H

#include "Appl/Application/Console.h"
#include "Appl/HMI/HMIManager/HMIManager.h"
#include "Appl/Parameters/ParametersManager/ParametersManager.h"

#include <QObject>
#include <QApplication>
#include <QString>
#include <QMap>
#include <memory>

namespace Appl
{
  class Application : public QObject
  {
      Q_OBJECT

    private:
      Q_DISABLE_COPY(Application)

    public:
      explicit Application(QObject *parent);

      int start(int argc, char *argv[]);

    private:
      enum class ArgumentType { BmpPathFolder, LogPathFolder, End };

      struct Argument
      {
        qint32 index;
        QString text;
      };

      static constexpr qint32 numberOfArguments = static_cast<qint32>(ArgumentType::End) + 1;

      const QString argumentGet(ArgumentType argumentType) const;

      std::unique_ptr<QApplication> appl;
      QMap<ArgumentType, Argument> argument;
      std::unique_ptr<Console> console;
      std::unique_ptr<HMI::HMIManager> hmiManager;
      std::unique_ptr<Parameters::ParametersManager> parametersManager;

    signals:
      void print(QString text);
  };
}
#endif // APPLICATION_H
