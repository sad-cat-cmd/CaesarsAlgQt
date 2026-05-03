#include <QCoreApplication>
#include <QCommandLineParser>
#include <QString>
#include <QStringList>
#include "legacyparser.h"

ListCommandOption * LISTCMDOPTION = nullptr;

inline void showExcMsg(const QString & strMsg, const QString & strProgUnit) {
    QTextStream out;
    out << strProgUnit << "\n";
    out << strMsg <<"\n";
}
inline void showExcMsg(const QString & strMsg, const QString & strProgUnit, const QString & strDataState) {
    QTextStream out;
    out << strProgUnit << "\n";
    out << strMsg << ": " << strDataState;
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
    listCmdOption->PushBack("m", "mode", "main", "Sets the program algorithm.");
    listCmdOption->PushBack("s", "shift", "main", "Sets the offset value for each char");
    listCmdOption->PushBack("i", "input", "main", "Sets the path of the file containing the text to encode/decode");
    listCmdOption->PushBack("o", "output", "main", "Sets the path of the file to which the encoded/decoded text will be saved.");
    LISTCMDOPTION = listCmdOption;
}

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    QCoreApplication::setApplicationName("CaesarsAlgoritm");
    QCoreApplication::setApplicationVersion("1.0");
    initListComandOption();
    try {
        Parser thisParser = Parser(LISTCMDOPTION, a);
        thisParser.operation();
    }
    catch (ExceptionHelpVersionParsing &exc) {
        exc.addMsgInbeginProgramUnit("main()->");
        showExcMsg(exc.getMsgExc(), exc.getNameProgramUnit());
        destroyListCommandOption();
    }
    catch (ExceptionQCommandLineParser &exc) {
        exc.addMsgInbeginProgramUnit("main()->");
        showExcMsg(exc.getMsgExc(), exc.getNameProgramUnit());
        destroyListCommandOption();
    }
    catch (ExceptionLegacyParser & exc) {
        exc.addMsgInbeginProgramUnit("main()->");
        showExcMsg(exc.getMsgError(), exc.getNameProgramUnit(), exc.getStateData());
        destroyListCommandOption();
    }
    catch (ExceptionTextFile & exc) {
        exc.addMsgInbeginProgramUnit("main()->");
        showExcMsg(exc.getMsgExc(), exc.getNameProgrammUnit());
        destroyListCommandOption();
    }
    catch (ExceptionInputValueOption & exc) {
        exc.addMsgInbeginProgramUnit("main()->");
        showExcMsg(exc.getMsgExc(), exc.getNameProgramUnit());
        destroyListCommandOption();
    }


    if (LISTCMDOPTION != nullptr) {delete LISTCMDOPTION;}
    return a.exec();
}
