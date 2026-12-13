#ifndef AUDIO_H
#define AUDIO_H

#include <QObject>
#include <QMap>

namespace Parameters
{
  class ParametersAudio : public QObject
  {
    Q_OBJECT
    Q_DISABLE_COPY(ParametersAudio)

    public:
      enum class OutputType { Speakers, Headphones };

      static constexpr qint8 volumeMin = -80;
      static constexpr qint8 volumeMax = 15;
      static constexpr qint8 volumeInit = -30;

      explicit ParametersAudio(QObject *parent);

      void volumeChangeBy(qint32 next);
      void muteChanged();
      void outputChanged(Parameters::ParametersAudio::OutputType output);

    private:
      QMap<OutputType, qint8> volume;
      bool mute;
      OutputType output;

    signals:
      void signalVolumePublish(qint8 speakers, qint8 headphones, bool mute);
      void signalOutputPublish(ParametersAudio::OutputType output);
  };
}
#endif // AUDIO_H
