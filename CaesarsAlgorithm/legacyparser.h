#ifndef LEGACYPARSER_H
#define LEGACYPARSER_H
#include "parserargscmd.h"
#include "encryptionalgorithm.h"
#include <exception>
#include <QFile>
#include <QTextStream>

class ExceptionLegacyParser : public std::exception {
    private:
    QString stateData;
    QString nameProgramUnit;
    QString excMsg;
    public:
    ExceptionLegacyParser(QString PexcMsg, QString PstateData , QString PnameProgramUnit) noexcept;
    QString getMsgError() noexcept;
    QString getNameProgramUnit() noexcept;
    QString getStateData() noexcept;
    void addMsgInbeginProgramUnit(QString addedString) noexcept;
};

class Parser : public BasicParserArgsCmd
{
private:
    QStringList requiredOption {"mode", "shift", "input", "output"};
    ValuesOptionLineCmd * pValuesOption = nullptr;
    CryptAlg * pCryptAlg = nullptr;
    FileTextInData * pfileInData = nullptr;
    FileTextOutData * pfileOutData = nullptr;
    QStringList getOption () noexcept;
    int crypt();
    int decrypt();
    void checkOptions();
    QString getCombineOption() noexcept;
    void initValuesOptionLineCmd() noexcept;
    QString getStrValueFromOption(QString strOption) noexcept;
public:
    Parser(ListCommandOption * ptrListCommandOption, QCoreApplication &app, const QString & DescriptionProgram);
    void operation();
    ~Parser() noexcept;
};
//pQCommandLineParser
#endif
