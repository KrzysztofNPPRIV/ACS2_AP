#include "Application.h"

namespace Appl
{

  Application::Application(QObject *parent) noexcept
    : QObject{parent},
      argument
      {
        { Application::ArgumentType::BmpPathFolder,   new Argument{ .index = static_cast<qint32>(ArgumentType::BmpPathFolder) + 1, .text = "" } },
        { Application::ArgumentType::LogPathFolder,   new Argument{ .index = static_cast<qint32>(ArgumentType::LogPathFolder) + 1, .text = "" } }
      }
  {
    appl = nullptr;
    console = nullptr;
    hmiManager = nullptr;
  }

  Application::~Application() noexcept
  {
    delete console;
    delete hmiManager;
  }

  int Application::start(int argc, char *argv[])
  {
    try
    {
      if (appl == nullptr)
      {
        QApplication appl{argc, argv};
        this->appl = &appl;

        if (argc == numberOfArguments)
        {
          for (auto iter = argument.begin(); iter != argument.end(); ++iter)
          {
            iter.value()->text = argv[iter.value()->index];
          }

          console = new Console{nullptr, argumentGet(Application::ArgumentType::LogPathFolder)};
          hmiManager = new HMI::HMIManager{nullptr};

          connect(this,
                  SIGNAL(print(QString)),
                  console,
                  SLOT(print(QString)));

          connect(hmiManager,
                  SIGNAL(print(QString)),
                  console,
                  SLOT(print(QString)));

          emit print("Application start");

          hmiManager->start(argumentGet(Application::ArgumentType::BmpPathFolder));

          return appl.exec();
        }
        else
        {
          appl.exit(1);
        }
      }
    }
    catch (const std::exception& e)
    {
      QString exception = QString::fromUtf8(e.what());
      emit print("Exception: " + exception);
      appl->exit(1);
    }

    return 1;
  }

  QString Application::argumentGet(ArgumentType argumentType) const noexcept
  {
    return argument[argumentType]->text;
  }

}
