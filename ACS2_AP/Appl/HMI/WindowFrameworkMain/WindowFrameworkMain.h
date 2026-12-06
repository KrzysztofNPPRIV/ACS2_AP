#ifndef WINDOWFRAMEWORKMAIN_H
#define WINDOWFRAMEWORKMAIN_H

#include "Appl/HMI/WindowMain/WindowMain.h"

#include <QObject>

namespace HMI
{
  class WindowFrameworkMain : public WindowMain
  {
      Q_OBJECT

    private:
      Q_DISABLE_COPY(WindowFrameworkMain)

    public:
      explicit WindowFrameworkMain(QWidget *parent) noexcept;
      virtual ~WindowFrameworkMain() noexcept;

      static void bmpPathFolderSet(QString bmpPathFolder) noexcept;

    protected:
      static constexpr qint32 sizeX = 1920;
      static constexpr qint32 sizeY = 1200;
      static constexpr qint32 posX = 0;
      static constexpr qint32 posY = 0;

      static QString bmpPathFolder;
  };
}
#endif // WINDOWFRAMEWORKMAIN_H
