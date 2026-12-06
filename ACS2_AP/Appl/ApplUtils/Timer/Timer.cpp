#include "Timer.h"

#include <stdexcept>

namespace ApplUtils
{
  Timer::Timer(qint32 msec, std::function<void()> func, Type type, QObject *parent)
    : QObject{parent}, func(std::move(func)),
      timer{new QTimer{this}}
  {
    if (parent == nullptr)
    {
      throw std::runtime_error("Timer parent null pointer");
    }

    switch (type)
    {
      case Timer::Type::SingleShot:
        connect(timer, SIGNAL(timeout()), this, SLOT(triggerSingleShot()));
        start(msec);
        break;

      case Timer::Type::Cyclic:
        connect(timer, SIGNAL(timeout()), this, SLOT(triggerCyclic()));
        if (msec != doNotStart)
        {
          start(msec);
        }
        break;

      default:
        throw std::runtime_error("Timer unsupported type");
    }
  }

  Timer::Timer(std::function<void ()> func, QObject *parent)
      : Timer{doNotStart, std::move(func), Timer::Type::Cyclic, parent}
  {

  }

  void Timer::start(qint32 msec)
  {
    if (msec < minValue)
    {
      throw std::runtime_error("Timer interval must be >= 0");
    }

    timer->start(msec);
  }

  void Timer::stop()
  {
    timer->stop();
  }

  void Timer::triggerSingleShot() noexcept
  {
    timer->stop();

    if (func)
    {
      func();
    }

    deleteLater();
  }

  void Timer::triggerCyclic() noexcept
  {
    if (func)
    {
      func();
    }
  }
}
