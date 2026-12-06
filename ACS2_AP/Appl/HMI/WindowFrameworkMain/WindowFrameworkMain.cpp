#include "WindowFrameworkMain.h"

namespace HMI
{

  QString WindowFrameworkMain::bmpPathFolder{};

  HMI::WindowFrameworkMain::WindowFrameworkMain(QWidget *parent) noexcept
      : WindowMain{parent,
                   bmpPathFolder,
                   sizeX,
                   sizeY,
                   posX,
                   posY}
  {

  }

  HMI::WindowFrameworkMain::~WindowFrameworkMain() noexcept
  {

  }

  void WindowFrameworkMain::bmpPathFolderSet(QString bmpPathFolder) noexcept
  {
    WindowFrameworkMain::bmpPathFolder = bmpPathFolder;
  }

}
