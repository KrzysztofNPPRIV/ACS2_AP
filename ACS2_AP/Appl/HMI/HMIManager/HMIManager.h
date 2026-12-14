#ifndef HMIMANAGER_H
#define HMIMANAGER_H

#include "Appl/HMI/WindowHome/WindowHome.h"
#include "Appl/Parameters/ParametersManager/ParametersManager.h"

#include <memory>

namespace HMI
{
  class HMIManager : public QObject
  {
      Q_OBJECT

    private:
      Q_DISABLE_COPY(HMIManager)

    public:
      explicit HMIManager(QObject *parent);

      void start(const QString &bmpFolderPath);

    private:
      enum class State { Init, Start };

      State state;
      std::unique_ptr<WindowHome> windowHome;

    signals:
      void print(QString text);
      void signalVolumeChangeBy(qint32 next);
      void signalMuteChanged();
      void signalOutputChanged(Parameters::ParametersAudio::OutputType output);
      void signalInputChanged(Parameters::ParametersAudio::InputType input);

    private slots:
      void slotVolumeChangeBy(qint32 next);
      void slotMuteChanged();
      void slotOutputChanged(Parameters::ParametersAudio::OutputType output);
      void slotInputChanged(Parameters::ParametersAudio::InputType input);

    public slots:
      void slotVolumePublish(qint8 speakers, qint8 headphones, bool mute);
      void slotOutputPublish(Parameters::ParametersAudio::OutputType output);
      void slotInputPublish(Parameters::ParametersAudio::InputType input);
  };
}
#endif // HMIMANAGER_H
