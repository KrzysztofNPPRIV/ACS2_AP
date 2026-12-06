#include "HMIManager.h"
#include "Appl/HMI/WindowFrameworkMain/WindowFrameworkMain.h"

namespace HMI
{

  HMIManager::HMIManager(QObject *parent) noexcept
    : QObject{parent}
  {
    state = HMIManager::State::Init;
  }

  HMI::HMIManager::~HMIManager() noexcept
  {
    if (state == HMIManager::State::Start)
    {
      delete windowHome;
    }
  }

  void HMIManager::start(QString bmpPathFolder)
  {
    if (state != HMIManager::State::Init)
    {
      throw std::runtime_error("HMIManager double initialization");
    }

    state = HMIManager::State::Start;

    emit print("HMIManager start");

    WindowFrameworkMain::bmpPathFolderSet(bmpPathFolder);

    windowHome = new WindowHome{nullptr};

    if (windowHome == nullptr)
    {
      throw std::runtime_error("HMIManager memory allocation failed");
    }

    windowHome->showWindow();
  }

}
