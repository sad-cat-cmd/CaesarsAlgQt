#include <QCoreApplication>
#include <QCommandLineParser>
#include <QString>
#include <QStringList>
#include "legacyparser.h"

ListCommandOption * LISTCMDOPTION = nullptr;

inline void showExcMsg(const QString & strMsg, const QString & strProgUnit) {
    QTextStream out(stderr);
    out << strProgUnit << "\n";
    out << strMsg <<"\n";
}
inline void showExcMsg(const QString & strMsg, const QString & strProgUnit, const QString & strDataState) {
    QTextStream out(stderr);
    out << strProgUnit << "\n";
    out << strMsg << ": " << strDataState <<"\n";
}
inline void destroyListCommandOption() {
    if (LISTCMDOPTION != nullptr) {
        delete LISTCMDOPTION;
        LISTCMDOPTION = nullptr;
        return;
    }
}
void initListComandOption () {
    ListCommandOption * listCmdOption {new ListCommandOption()};
    listCmdOption->PushBack("h", "help",
                            "Показать справочную информацию", "main");
    listCmdOption->PushBack("v", "version",
                            "Показать информацию о версии приложения", "main");
    listCmdOption->PushBack("m", "mode",
                            "Задает алгоритм : кодирование (crypt) или декодирование (decrypt)", "main");
    listCmdOption->PushBack("s", "shift",
                            "Задает смещение для алгоритма (число)", "main");
    listCmdOption->PushBack("i", "input",
                            "Задает путь к входному файлу с текстом для кодирования/декодирования", "main");
    listCmdOption->PushBack("o", "output",
                            "Задает путь к выходному файлу с закодированным или декодированным текстом", "main");

    LISTCMDOPTION = listCmdOption;
}

inline void QCoreApplicationSetting(QCoreApplication & app){
    app.setApplicationName("CaesarsAlgoritm");
    app.setApplicationVersion("1.0");
}

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    QCoreApplicationSetting(a);
    initListComandOption();
    try {
        Parser thisParser = Parser(LISTCMDOPTION, a, QString("Шифр Цезаря - инструмент для шифрования и дешифрования теста с помощью сдвига"));
        thisParser.operation();
    }
    catch (ExceptionHelpVersionParsing &exc) {
        exc.addMsgInbeginProgramUnit("main()->");
        showExcMsg(exc.getMsgExc(), exc.getNameProgramUnit(), exc.getOptionName());
        destroyListCommandOption();
        return 1;
    }
    catch (ExceptionQCommandLineParser &exc) {
        exc.addMsgInbeginProgramUnit("main()->");
        showExcMsg(exc.getMsgExc(), exc.getNameProgramUnit());
        destroyListCommandOption();
        return 1;
    }
    catch (ExceptionLegacyParser & exc) {
        exc.addMsgInbeginProgramUnit("main()->");
        showExcMsg(exc.getMsgError(), exc.getNameProgramUnit(), exc.getStateData());
        destroyListCommandOption();
        return 1;
    }
    catch (ExceptionTextFile & exc) {
        exc.addMsgInbeginProgramUnit("main()->");
        showExcMsg(exc.getMsgExc(), exc.getNameProgrammUnit());
        destroyListCommandOption();
        return 1;
    }
    catch (ExceptionInputValueOption & exc) {
        exc.addMsgInbeginProgramUnit("main()->");
        showExcMsg(exc.getMsgExc(), exc.getNameProgramUnit());
        destroyListCommandOption();
        return a.exec();
    }


    destroyListCommandOption();
    return a.exec();
}
