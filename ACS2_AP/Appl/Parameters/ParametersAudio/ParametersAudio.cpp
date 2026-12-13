#include "ParametersAudio.h"
#include "Appl/ApplUtils/Timer/Timer.h"

namespace Parameters
{
  ParametersAudio::ParametersAudio(QObject *parent)
    : QObject{parent},
      volume
      {
        { ParametersAudio::OutputType::Speakers, volumeInit },
        { ParametersAudio::OutputType::Headphones, volumeInit }
      },
    mute{false},
    output{ParametersAudio::OutputType::Speakers}
  {
    ApplUtils::timerSingleShot(10,
                               this,
                               [this]() { emit signalVolumePublish(volume.value(ParametersAudio::OutputType::Speakers),
                                                                   volume.value(ParametersAudio::OutputType::Headphones),
                                                                   mute);
                                          emit signalOutputPublish(output); });
  }

  void ParametersAudio::volumeChangeBy(qint32 next)
  {
    volume.insert(output, next);

    if (mute && next > volumeMin)
    {
      mute = false;
    }

    emit signalVolumePublish(volume.value(ParametersAudio::OutputType::Speakers),
                             volume.value(ParametersAudio::OutputType::Headphones),
                             mute);
  }

  void ParametersAudio::muteChanged()
  {
    mute = !mute;

    emit signalVolumePublish(volume.value(ParametersAudio::OutputType::Speakers),
                             volume.value(ParametersAudio::OutputType::Headphones),
                             mute);
  }

  void ParametersAudio::outputChanged(OutputType output)
  {
    this->output = output;

    emit signalOutputPublish(this->output);
  }
}
