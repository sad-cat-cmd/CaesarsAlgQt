#ifndef PARSERARGSCMD_H
#define PARSERARGSCMD_H
#include <QString>
#include <QCommandLineParser>
#include <QStringList>
#include <QList>

class ExceptionQCommandLineParser : public std::exception {
    private:
    QString nameProgramUnit;
    QString msgExc;
    public:
    ExceptionQCommandLineParser(QString PmsgException, QString PnameProgramUnit) noexcept;
    QString getNameProgramUnit() noexcept;
    QString getMsgExc() noexcept;
    void addMsgInbeginProgramUnit(QString addedString) noexcept;
};
class ExceptionHelpVersionParsing : public std::exception {
    private:
    QString nameProgramUnit;
    QString optionName;
    QString msgExc;
    public:
    ExceptionHelpVersionParsing(QString PoptionName, QString PmsgExc, QString PnameProgramUnit) noexcept;
    QString getOptionName() noexcept;
    QString getMsgExc() noexcept;
    QString getNameProgramUnit() noexcept;
    void addMsgInbeginProgramUnit(QString addedString) noexcept;
};
class ReturnBasicParserException : public std::exception {
    private:
    int exeCode;
    public:
    ReturnBasicParserException(int executeCode) noexcept;
    int getExecuteCode() noexcept;
};

struct UnitCommandOption
{
private:
    QCommandLineOption QCLO;
public:
    UnitCommandOption(const UnitCommandOption &linkUnitCommandOption) noexcept;
    UnitCommandOption(QString PshortFlag , QString PlongFlag, QString PdescriptionFlag, QString PdescriptionName) noexcept;
    QCommandLineOption getQCommandLineOption() const noexcept;
};
class ListCommandOption {
    private:
    QList <UnitCommandOption *> listComandOption;
    public:
    ListCommandOption() noexcept;
    void PushBack (QString PshortFlag , QString PlongFlag, QString PdescriptionFlag, QString PdescriptionName) noexcept;
    qsizetype getSize() noexcept;
    UnitCommandOption*  operator [] (qsizetype index) noexcept;
    ~ListCommandOption();
};
class BasicParserArgsCmd
{
private:
    QCoreApplication &lApp;
    QString basicDescription;
    void initQCommandLineParser();
protected:
    QCommandLineParser * pQCommandLineParser;
    ListCommandOption * pListCommandOption;
public:
    void showHelpInfo(int countOption) noexcept;
    void showVersionInfo() noexcept;
    inline int checkContainsUniqueOption (int & countArg, const QString & nameOption) noexcept;
    BasicParserArgsCmd(ListCommandOption * ptrListCommandOption, QCoreApplication &app, const QString & DescriptionProgram);
    ~BasicParserArgsCmd() noexcept;
};
#endif // PARSERARGSCMD_H
