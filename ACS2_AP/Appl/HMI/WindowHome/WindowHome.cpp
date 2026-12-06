#include "WindowHome.h"

#include "Appl/ApplUtils/Timer/Timer.h"

namespace HMI
{

  HMI::WindowHome::WindowHome(QWidget *parent) noexcept
    : WindowFrameworkMain{parent}
  {
    ApplUtils::timerCyclic(1000, this, [this]()
    {

    });
  }



  HMI::WindowHome::~WindowHome() noexcept
  {

  }

}
