#ifndef PARAMETERSMANAGER_H
#define PARAMETERSMANAGER_H

#include "Appl/Parameters/ParametersAudio/ParametersAudio.h"

#include <QObject>
#include <memory>

namespace Parameters
{
  class ParametersManager : public QObject
  {
      Q_OBJECT
      Q_DISABLE_COPY(ParametersManager)

    public:
      explicit ParametersManager(QObject *parent);

    private:
      std::unique_ptr<ParametersAudio> parametersAudio;

    signals:
      void signalVolumePublish(qint8 speakers, qint8 headphones, bool mute);
      void signalOutputPublish(Parameters::ParametersAudio::OutputType output);

    private slots:
      void slotVolumePublish(qint8 speakers, qint8 headphones, bool mute);
      void slotOutputPublish(ParametersAudio::OutputType output);

    public slots:
      void slotVolumeChangeBy(qint32 next);
      void slotMuteChanged();
      void slotOutputChanged(Parameters::ParametersAudio::OutputType output);
  };
}
#endif // PARAMETERSMANAGER_H
