#include "WindowFrameworkMain.h"

#include <stdexcept>

namespace HMI
{

  QString WindowFrameworkMain::bmpFolderPath{};

  WindowFrameworkMain::WindowFrameworkMain(QWidget *parent)
    : WindowMain{parent,
                 bmpFolderPath,
                 sizeX,
                 sizeY,
                 posX,
                 posY}
  {
    if (bmpFolderPath.isEmpty())
    {
      throw std::runtime_error("Bitmap folder path is empty");
    }
  }

  void WindowFrameworkMain::bmpFolderPathSet(QString bmpFolderPath)
  {
    WindowFrameworkMain::bmpFolderPath = std::move(bmpFolderPath);
  }

}
