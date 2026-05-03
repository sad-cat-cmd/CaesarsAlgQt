#include "legacyparser.h"

ExceptionLegacyParser::ExceptionLegacyParser(QString PexcMsg, QString PstateData , QString PnameProgramUnit) noexcept:
    excMsg (PexcMsg), stateData(PstateData), nameProgramUnit(PnameProgramUnit)
{}
QString ExceptionLegacyParser::getMsgError() noexcept
{
    return excMsg;
}
QString ExceptionLegacyParser::getNameProgramUnit() noexcept
{
    return nameProgramUnit;
}
QString ExceptionLegacyParser::getStateData() noexcept
{
    return stateData;
}
void ExceptionLegacyParser::addMsgInbeginProgramUnit(QString addedString) noexcept
{
    QString newNameProgramUnit = addedString + "->" + nameProgramUnit;
    nameProgramUnit = newNameProgramUnit;
}

Parser::Parser(ListCommandOption * ptrListCommandOption, QCoreApplication &app, const QString & DescriptionProgram)
    try : BasicParserArgsCmd(ptrListCommandOption, app, DescriptionProgram)
{}
catch (ExceptionQCommandLineParser & exc)
{
    exc.addMsgInbeginProgramUnit("Parser::Parser()->");
    throw exc;;
}
catch (ExceptionHelpVersionParsing & exc)
{
    exc.addMsgInbeginProgramUnit("Parser::Parser()->");
    throw exc;
}
int Parser::crypt()
{
    return 1;
}
int Parser::decrypt()
{
    return 1;
}
void Parser::initValuesOptionLineCmd() noexcept
{
    pValuesOption = new ValuesOptionLineCmd();
    QStringList lsitAllOptionNames = pQCommandLineParser->optionNames();
    for (int i = 0; i < lsitAllOptionNames.size(); i++) {
        QString value = pQCommandLineParser->value(lsitAllOptionNames.at(i));
        switch (i) {
        case 0:
            pValuesOption->mode = value;
            break;
        case 1:
            pValuesOption->offset = value;
            break;
        case 2:
            pValuesOption->pathInFile = value.toStdString();
            break;
        case 3:
            pValuesOption->pathOutFile = value.toStdString();
            break;
        default:
            break;
        }
    }
}
QString Parser::getCombineOption() noexcept
{
    QString combinedStr;
    QStringList listAllOptionNames = pQCommandLineParser->optionNames();
    for (int i = 0; i < listAllOptionNames.size(); i++) {
        combinedStr+= listAllOptionNames.at(i);
        combinedStr+= " | ";
    }
    return combinedStr;
}
QStringList Parser::getOption() noexcept
{
    QStringList listResiltOptions;
    QStringList lsitAllOptionNames = pQCommandLineParser->optionNames();

    for (int i = 0 ; i < lsitAllOptionNames.size(); i++) {
        if (pQCommandLineParser->isSet(lsitAllOptionNames.at(i))) {
            listResiltOptions.append(lsitAllOptionNames.at(i));
        }
    }
    return listResiltOptions;
}
void Parser::checkOptions()
{
    QString nameProgramUnit = "Parser::checkOptions()";
    QStringList setOption = getOption();
    for (int i = 0; i < requiredOption.size(); i++) {
        if (!setOption.at(i).contains(requiredOption.at(i))) {
            throw ExceptionLegacyParser("Неправильный порядок аргументов", getCombineOption(), nameProgramUnit);
        }
    }
}
void Parser::operation()
{
    QString nameProgramUnit = "Parser::operation()";
    try {
        checkOptions();
    }
    catch (ExceptionLegacyParser & exc) {
        exc.addMsgInbeginProgramUnit(nameProgramUnit);
        throw exc;
    }
    initValuesOptionLineCmd();
    pCryptAlg = new CryptAlg(&pValuesOption);
    try {
        pCryptAlg->initValueOption();
    }
    catch(ExceptionTextFile & exc) {
        exc.addMsgInbeginProgramUnit(nameProgramUnit);
        throw exc;
    }
    catch(ExceptionInputValueOption & exc) {
        exc.addMsgInbeginProgramUnit(nameProgramUnit);
        throw exc;
    }

    try {
        pCryptAlg->operation();
    }
    catch (ExceptionTextFile & exc) {
        exc.addMsgInbeginProgramUnit("Parser::operation()->");
        throw exc;
    }

    //pValuesOption = new ValuesOptionLineCmd();


    return;
}

Parser::~Parser() noexcept
{
    if (pCryptAlg != nullptr) {
        delete pValuesOption;
        pValuesOption = nullptr;
    }
    if (pCryptAlg != nullptr) {
        delete pCryptAlg;
        pCryptAlg = nullptr;
    }
    if (pfileInData != nullptr) {
        delete pfileInData;
        pfileInData = nullptr;
    }
    if (pfileOutData != nullptr) {
        delete pfileOutData;
        pfileOutData = nullptr;
    }
}
