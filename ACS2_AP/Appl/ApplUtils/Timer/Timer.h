#ifndef TIMER_H
#define TIMER_H

#include <QObject>
#include <QTimer>
#include <functional>
#include <stdexcept>

namespace ApplUtils
{
  class Timer : public QObject
  {
      Q_OBJECT

    private:
      Q_DISABLE_COPY(Timer)

    public:
      enum class Type { SingleShot, Cyclic };

      explicit Timer(qint32 msec, std::function<void()> func, Type type, QObject *parent);
      explicit Timer(std::function<void()> func, QObject *parent);

      void start(qint32 msec);
      void stop();

    private:
      static constexpr qint32 doNotStart = -1;
      static constexpr qint32 minValue = 0;

      std::function<void()> func;
      QTimer *timer;

    private slots:
      void triggerSingleShot() noexcept;
      void triggerCyclic() noexcept;
  };

  inline void timerSingleShot(qint32 msec, QObject *parent, std::function<void()> func)
  {
    new Timer(msec, std::move(func), Timer::Type::SingleShot, parent);
  }

  inline Timer *timerCyclic(qint32 msec, QObject *parent, std::function<void()> func)
  {
    return new Timer(msec, std::move(func), Timer::Type::Cyclic, parent);
  }

  inline Timer *timerCyclic(QObject *parent, std::function<void()> func)
  {
    return new Timer(std::move(func), parent);
  }
}

#endif // TIMER_H
