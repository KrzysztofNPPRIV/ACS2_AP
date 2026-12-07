#include "HMIManager.h"

#include <stdexcept>

namespace HMI
{

  HMIManager::HMIManager(QObject *parent)
    : QObject{parent},
      state{HMIManager::State::Init}
  {

  }

  void HMIManager::start(QString bmpFolderPath)
  {
    if (state != HMIManager::State::Init)
    {
      throw std::runtime_error("HMIManager double initialization");
    }

    emit print("HMIManager start");

    windowHome.reset(new WindowHome{nullptr, bmpFolderPath, WindowMain::WindowType::Window_1920x1200});

    state = HMIManager::State::Start;

    windowHome->showWindow();
  }

}
