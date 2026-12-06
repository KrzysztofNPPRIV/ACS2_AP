#ifndef WINDOWHOME_H
#define WINDOWHOME_H

#include "Appl/HMI/WindowFrameworkMain/WindowFrameworkMain.h"

namespace HMI
{
  class WindowHome : public WindowFrameworkMain
  {
      Q_OBJECT

    private:
      Q_DISABLE_COPY(WindowHome)

    public:
      explicit WindowHome(QWidget *parent);
  };
}
#endif // WINDOWHOME_H
