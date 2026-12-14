#include "ParametersManager.h"

namespace Parameters
{
  ParametersManager::ParametersManager(QObject *parent)
    : QObject{parent}
  {
    parametersAudio.reset(new ParametersAudio{this});

    connect(parametersAudio.get(),
            SIGNAL(signalVolumePublish(qint8,qint8,bool)),
            this,
            SLOT(slotVolumePublish(qint8,qint8,bool)));

    connect(parametersAudio.get(),
            SIGNAL(signalOutputPublish(ParametersAudio::OutputType)),
            this,
            SLOT(slotOutputPublish(ParametersAudio::OutputType)));

    connect(parametersAudio.get(),
            SIGNAL(signalInputPublish(ParametersAudio::InputType)),
            this,
            SLOT(slotInputPublish(ParametersAudio::InputType)));
  }

  void ParametersManager::slotVolumePublish(qint8 speakers, qint8 headphones, bool mute)
  {
    emit signalVolumePublish(speakers, headphones, mute);
  }

  void ParametersManager::slotOutputPublish(ParametersAudio::OutputType output)
  {
    emit signalOutputPublish(output);
  }

  void ParametersManager::slotInputPublish(ParametersAudio::InputType input)
  {
    emit signalInputPublish(input);
  }

  void ParametersManager::slotVolumeChangeBy(qint32 next)
  {
    if (parametersAudio != nullptr)
    {
      parametersAudio->volumeChangeBy(next);
    }
  }

  void ParametersManager::slotMuteChanged()
  {
    if (parametersAudio != nullptr)
    {
      parametersAudio->muteChanged();
    }
  }

  void ParametersManager::slotOutputChanged(ParametersAudio::OutputType output)
  {
    if (parametersAudio != nullptr)
    {
      parametersAudio->outputChanged(output);
    }
  }

  void ParametersManager::slotInputChanged(ParametersAudio::InputType input)
  {
    if (parametersAudio != nullptr)
    {
      parametersAudio->inputChanged(input);
    }
  }
}
