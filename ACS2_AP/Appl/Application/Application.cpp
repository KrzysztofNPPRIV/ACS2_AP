#include "Application.h"

namespace Appl
{

  Application::Application(QObject *parent)
    : QObject{parent},
      argument
      {
        { Application::ArgumentType::BmpPathFolder,   { static_cast<qint32>(ArgumentType::BmpPathFolder) + 1, "" } },
        { Application::ArgumentType::LogPathFolder,   { static_cast<qint32>(ArgumentType::LogPathFolder) + 1, "" } }
      }
  {

  }

  int Application::start(int argc, char *argv[])
  {
    try
    {
      if (appl == nullptr)
      {
        appl.reset(new QApplication{argc, argv});

        if (argc == numberOfArguments)
        {
          for (auto iter = argument.begin(); iter != argument.end(); ++iter)
          {
            iter.value().text = QString::fromLocal8Bit(argv[iter.value().index]);
          }

          console.reset(new Console{nullptr, argumentGet(Application::ArgumentType::LogPathFolder)});
          hmiManager.reset(new HMI::HMIManager{nullptr});
          hmiManager->start(argumentGet(Application::ArgumentType::BmpPathFolder));
          parametersManager.reset(new Parameters::ParametersManager{nullptr});

          connect(this,
                  SIGNAL(print(QString)),
                  console.get(),
                  SLOT(print(QString)));

          connect(hmiManager.get(),
                  SIGNAL(print(QString)),
                  console.get(),
                  SLOT(print(QString)));

          connect(parametersManager.get(),
                  SIGNAL(signalVolumePublish(qint8,qint8,bool)),
                  hmiManager.get(),
                  SLOT(slotVolumePublish(qint8,qint8,bool)));

          connect(parametersManager.get(),
                  SIGNAL(signalOutputPublish(Parameters::ParametersAudio::OutputType)),
                  hmiManager.get(),
                  SLOT(slotOutputPublish(Parameters::ParametersAudio::OutputType)));

          connect(parametersManager.get(),
                  SIGNAL(signalInputPublish(Parameters::ParametersAudio::InputType)),
                  hmiManager.get(),
                  SLOT(slotInputPublish(Parameters::ParametersAudio::InputType)));

          connect(hmiManager.get(),
                  SIGNAL(signalVolumeChangeBy(qint32)),
                  parametersManager.get(),
                  SLOT(slotVolumeChangeBy(qint32)));

          connect(hmiManager.get(),
                  SIGNAL(signalMuteChanged()),
                  parametersManager.get(),
                  SLOT(slotMuteChanged()));

          connect(hmiManager.get(),
                  SIGNAL(signalOutputChanged(Parameters::ParametersAudio::OutputType)),
                  parametersManager.get(),
                  SLOT(slotOutputChanged(Parameters::ParametersAudio::OutputType)));

          connect(hmiManager.get(),
                  SIGNAL(signalInputChanged(Parameters::ParametersAudio::InputType)),
                  parametersManager.get(),
                  SLOT(slotInputChanged(Parameters::ParametersAudio::InputType)));

          emit print("Application start");

          return appl->exec();
        }
      }
    }
    catch (const std::exception& e)
    {
      QString exception = QString::fromUtf8(e.what());
      emit print("Exception: " + exception);
    }

    return 1;
  }

  const QString Application::argumentGet(ArgumentType argumentType) const
  {
    return argument.value(argumentType).text;
  }

}
