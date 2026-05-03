#include "parserargscmd.h"

ExceptionQCommandLineParser::ExceptionQCommandLineParser(QString PmsgException, QString PnameProgramUnit) noexcept
    : msgExc(PmsgException), nameProgramUnit(PnameProgramUnit)
{}
QString ExceptionQCommandLineParser::getMsgExc() noexcept
{
    return msgExc;
}
QString ExceptionQCommandLineParser::getNameProgramUnit() noexcept
{
    return nameProgramUnit;
}
void ExceptionQCommandLineParser::addMsgInbeginProgramUnit(QString addedString) noexcept
{
    QString newNameProgramUnit = addedString + "->" +nameProgramUnit;
    nameProgramUnit = newNameProgramUnit;
}

ExceptionHelpVersionParsing::ExceptionHelpVersionParsing(QString PoptionName, QString PmsgExc, QString PnameProgramUnit) noexcept :
    optionName(PoptionName), msgExc(PmsgExc), nameProgramUnit(PnameProgramUnit)
{}
QString ExceptionHelpVersionParsing::getNameProgramUnit() noexcept
{
    return nameProgramUnit;
}
QString ExceptionHelpVersionParsing::getMsgExc() noexcept
{
    return msgExc;
}
QString ExceptionHelpVersionParsing::getOptionName() noexcept
{
    return optionName;
}
void ExceptionHelpVersionParsing::addMsgInbeginProgramUnit(QString addedString) noexcept
{
    QString newNameProgramUnit = addedString + "->" + nameProgramUnit;
    nameProgramUnit = newNameProgramUnit;
}

UnitCommandOption::UnitCommandOption(QString PshortFlag , QString PlongFlag, QString PdescriptionFlag, QString PdescriptionName) noexcept
    : QCLO(QStringList() << PshortFlag << PlongFlag,
           QCoreApplication::translate(PdescriptionName.toLocal8Bit().data(), PdescriptionFlag.toLocal8Bit().data()))
{}
QCommandLineOption UnitCommandOption::GetQCommandLineOption() const noexcept
{
    return QCLO;
}

ListCommandOption::ListCommandOption() noexcept
    : listComandOption()
{}
void ListCommandOption::PushBack(QString PshortFlag , QString PlongFlag, QString PdescriptionFlag, QString PdescriptionName) noexcept
{
    UnitCommandOption * newUnitCommandOption = new UnitCommandOption(PshortFlag, PlongFlag, PdescriptionFlag, PdescriptionName);
    //UnitCommandOption TempUnitCommandOption(PshortFlag, PlongFlag, PdescriptionFlag, PdescriptionName);
    listComandOption.insert(listComandOption.size(),newUnitCommandOption);
}
qsizetype ListCommandOption::getSize() noexcept
{
    return listComandOption.size();
}
UnitCommandOption * ListCommandOption::operator [] (qsizetype index) noexcept
{
    //return listComandOption.at(index);
    return listComandOption[index];
}
ListCommandOption::~ListCommandOption()
{
    for (int i = 0; i < listComandOption.size(); i++) {
        if (listComandOption[i] != nullptr) {
            delete listComandOption[i];
            listComandOption[i] = nullptr;
        }
    }
}

BasicParserArgsCmd::BasicParserArgsCmd(ListCommandOption *ptrListCommandOption, QCoreApplication &app)
    : basicDescription("helper"), pListCommandOption (ptrListCommandOption), lApp(app)
{
    try {
        initQCommandLineParser();
    }
    catch (ExceptionQCommandLineParser & exc) {
        throw exc;
    }
    catch (ExceptionHelpVersionParsing & exc) {
        throw exc;
    }
}
BasicParserArgsCmd::~BasicParserArgsCmd() noexcept
{
    if (pQCommandLineParser != nullptr) {
        delete pQCommandLineParser;
        pQCommandLineParser = nullptr;
    }
    if (pListCommandOption != nullptr) {
        delete pListCommandOption;
        pListCommandOption = nullptr;
    }
}
void BasicParserArgsCmd::initQCommandLineParser()
{
    QString nameProgramUnit = "BasicParserArgsCmd::initQCommandLineParser()";
    pQCommandLineParser = new QCommandLineParser;
    pQCommandLineParser->setApplicationDescription(basicDescription);
    pQCommandLineParser->addHelpOption();
    pQCommandLineParser->addVersionOption();
    for (qsizetype i = 0; i < pListCommandOption->getSize(); i++) {
        pQCommandLineParser->addOption(pListCommandOption->operator[](i)->GetQCommandLineOption());
    }
    if (!pQCommandLineParser->parse(lApp.arguments())) {throw ExceptionQCommandLineParser(pQCommandLineParser->errorText(), nameProgramUnit);}
    int countArgs = lApp.arguments().size();
    if (pQCommandLineParser->isSet("help") && countArgs == 2) {pQCommandLineParser->showHelp(0);}
    else {throw ExceptionHelpVersionParsing("--help , -i " , " Error : Option use with the others Option. ", nameProgramUnit);}
    if (pQCommandLineParser->isSet("version") && countArgs == 2) {pQCommandLineParser->showVersion();}
    else {throw ExceptionHelpVersionParsing("--version , -v " , " Error : Option use with the others Option. ", nameProgramUnit);}
}


