#ifndef WINDOWFRAMEWORKMAIN_H
#define WINDOWFRAMEWORKMAIN_H

#include "Appl/HMI/WindowMain/WindowMain.h"

namespace HMI
{
  class WindowFrameworkMain : public WindowMain
  {
      Q_OBJECT

    private:
      Q_DISABLE_COPY(WindowFrameworkMain)

    public:
      explicit WindowFrameworkMain(QWidget *parent);

      static void bmpFolderPathSet(QString bmpFolderPath);

    protected:
      static constexpr qint32 sizeX = 1920;
      static constexpr qint32 sizeY = 1200;
      static constexpr qint32 posX = 0;
      static constexpr qint32 posY = 0;

    private:
      static QString bmpFolderPath;
  };
}
#endif // WINDOWFRAMEWORKMAIN_H
