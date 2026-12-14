#include "HMIManager.h"

#include <stdexcept>

namespace HMI
{

  HMIManager::HMIManager(QObject *parent)
    : QObject{parent},
      state{HMIManager::State::Init}
  {

  }

  void HMIManager::start(const QString &bmpFolderPath)
  {
    if (state != HMIManager::State::Init)
    {
      throw std::runtime_error("HMIManager double initialization");
    }

    emit print("HMIManager start");

    windowHome.reset(new WindowHome{nullptr, bmpFolderPath, WindowMain::WindowType::Window_1920x1200});

    connect(windowHome.get(),
            SIGNAL(signalVolumeChangeBy(qint32)),
            this,
            SLOT(slotVolumeChangeBy(qint32)));

    connect(windowHome.get(),
            SIGNAL(signalMuteChanged()),
            this,
            SLOT(slotMuteChanged()));

    connect(windowHome.get(),
            SIGNAL(signalOutputChanged(Parameters::ParametersAudio::OutputType)),
            this,
            SLOT(slotOutputChanged(Parameters::ParametersAudio::OutputType)));

    connect(windowHome.get(),
            SIGNAL(signalInputChanged(Parameters::ParametersAudio::InputType)),
            this,
            SLOT(slotInputChanged(Parameters::ParametersAudio::InputType)));

    state = HMIManager::State::Start;

    windowHome->showWindow();
  }

  void HMIManager::slotVolumePublish(qint8 speakers, qint8 headphones, bool mute)
  {
    if (windowHome != nullptr)
    {
      windowHome->volumeSet(speakers, headphones, mute);
    }
  }

  void HMIManager::slotOutputPublish(Parameters::ParametersAudio::OutputType output)
  {
    if (windowHome != nullptr)
    {
      windowHome->outputSet(output);
    }
  }

  void HMIManager::slotInputPublish(Parameters::ParametersAudio::InputType input)
  {
    if (windowHome != nullptr)
    {
      windowHome->inputSet(input);
    }
  }

  void HMIManager::slotVolumeChangeBy(qint32 next)
  {
    emit signalVolumeChangeBy(next);
  }

  void HMIManager::slotMuteChanged()
  {
    emit signalMuteChanged();
  }

  void HMIManager::slotOutputChanged(Parameters::ParametersAudio::OutputType output)
  {
    emit signalOutputChanged(output);
  }

  void HMIManager::slotInputChanged(Parameters::ParametersAudio::InputType input)
  {
    emit signalInputChanged(input);
  }

}
