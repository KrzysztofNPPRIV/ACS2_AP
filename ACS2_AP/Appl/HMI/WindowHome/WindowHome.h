#ifndef WINDOWHOME_H
#define WINDOWHOME_H

#include "Appl/HMI/WindowFrameworkMain/WindowFrameworkMain.h"

#include <QObject>

namespace HMI
{
  class WindowHome : public WindowFrameworkMain
  {
      Q_OBJECT

    private:
      Q_DISABLE_COPY(WindowHome)

    public:
      explicit WindowHome(QWidget *parent) noexcept;
      virtual ~WindowHome() noexcept;
  };
}
#endif // WINDOWHOME_H
