#ifndef HMIMANAGER_H
#define HMIMANAGER_H

#include "Appl/HMI/WindowHome/WindowHome.h"

#include <memory>

namespace HMI
{
  class HMIManager : public QObject
  {
      Q_OBJECT

    private:
      Q_DISABLE_COPY(HMIManager)

    public:
      explicit HMIManager(QObject *parent);

      void start(QString bmpFolderPath);

    private:
      enum class State { Init, Start };

      State state;
      std::unique_ptr<WindowHome> windowHome;

    signals:
      void print(QString text);
  };
}
#endif // HMIMANAGER_H
