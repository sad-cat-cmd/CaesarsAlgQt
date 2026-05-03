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

ReturnBasicParserException::ReturnBasicParserException(int executeCode) noexcept
    : exeCode(executeCode)
{}
int ReturnBasicParserException::getExecuteCode() noexcept
{
    return exeCode;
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
QCommandLineOption UnitCommandOption::getQCommandLineOption() const noexcept
{
    return QCLO;
}

ListCommandOption::ListCommandOption() noexcept
    : listComandOption()
{}
void ListCommandOption::PushBack(QString PshortFlag , QString PlongFlag, QString PdescriptionFlag, QString PdescriptionName) noexcept
{
    UnitCommandOption * newUnitCommandOption = new UnitCommandOption(PshortFlag, PlongFlag, PdescriptionFlag, PdescriptionName);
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

BasicParserArgsCmd::BasicParserArgsCmd(ListCommandOption *ptrListCommandOption, QCoreApplication &app, const QString & DescriptionProgram)
    : basicDescription(DescriptionProgram), pListCommandOption (ptrListCommandOption), lApp(app)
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
void BasicParserArgsCmd::showHelpInfo(int countOption) noexcept{
    QTextStream out(stdout);
    QStringList listStrOptionName;
    QStringList listStrDescription;
    out << basicDescription << "\n" << "Опции:" << "\n";
    for (int i = 0; i < pListCommandOption->getSize(); i++) {
        UnitCommandOption * pOneOption = (*pListCommandOption)[i];
        QString strOut = "";
        for (auto iter = pOneOption->getQCommandLineOption().names().begin();
             iter!= pOneOption->getQCommandLineOption().names().end();
             i++) {
            if (iter->length() == 1) {
                strOut += "-" + *iter + ", ";
            }
            else {
                strOut += "--" + *iter;
            }
        }
        listStrOptionName.append(strOut);
        strOut = "";
        listStrDescription.append(pOneOption->getQCommandLineOption().description());
    }
    int maxLength = 0;
    for (auto iter = listStrOptionName.begin();
         iter != listStrOptionName.end();
         iter++) {
        if (maxLength < iter->length()) {
            maxLength = iter->length();
        }
    }
    for (auto iter = listStrOptionName.begin();
         iter != listStrOptionName.end();
         iter++) {
        int difLength = maxLength - iter->length()
    }
}
void BasicParserArgsCmd::showVersionInfo() noexcept {
    QTextStream out (stdout);
    out << lApp.applicationName() + ", версия: " + lApp.applicationVersion();
    return;
}
inline int BasicParserArgsCmd::checkContainsUniqueOption(int & countArg, const QString & nameOption) noexcept {
    if (pQCommandLineParser->isSet(nameOption) && countArg == 2) {
        if (!nameOption.compare("help")) {
            pQCommandLineParser->showHelp(0);
        }
        if (!nameOption.compare("version")) {
            pQCommandLineParser->showVersion();
        }
    }
    if (pQCommandLineParser->isSet(nameOption) && countArg > 2) {
        return 1;
    }
    return 0;
}
void BasicParserArgsCmd::initQCommandLineParser()
{
    QString nameProgramUnit = "BasicParserArgsCmd::initQCommandLineParser()";
    pQCommandLineParser = new QCommandLineParser;
    pQCommandLineParser->setApplicationDescription(basicDescription);
    // pQCommandLineParser->addHelpOption();
    // pQCommandLineParser->addVersionOption();
    for (qsizetype i = 0; i < pListCommandOption->getSize(); i++) {
        pQCommandLineParser->addOption(pListCommandOption->operator[](i)->getQCommandLineOption());
    }
    if (!pQCommandLineParser->parse(lApp.arguments())) {
        throw ExceptionQCommandLineParser(pQCommandLineParser->errorText(),
                                          nameProgramUnit);
    }
    int countArgs = lApp.arguments().size();
    int resultContainsOption = checkContainsUniqueOption (countArgs, QString("help"));
    if (resultContainsOption == 1) {
        throw ExceptionHelpVersionParsing("--help , -h " ,
                                          "Ошбика: Опция не может использоваться с другими опциями.",
                                          nameProgramUnit);
    }
    resultContainsOption = checkContainsUniqueOption (countArgs, QString("version"));
    if (resultContainsOption == 1){
        throw ExceptionHelpVersionParsing("--version , -v " ,
                                          "Ошибка : Опция не может использоваться с другими опциями. Используйте --help для подробной информации",
                                          nameProgramUnit);
    }
}


