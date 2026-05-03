#ifndef FILEWORK_H
#define FILEWORK_H

//#include <exception>
#include <filesystem>
#include <QFile>
#include <QTextStream>

struct UnitChunchFile
{
public:
    QString buffer;
    UnitChunchFile(QString & buf) noexcept;
};

class BasicFileText{
protected:
    QStringList listValidExtension {"txt", "json", "data", "log", "cfg", "conf", "ini", "csv", "xml",
                                   "yaml" , "jml", "md", "markdown"};
    QStringList listInvalidSymbol {"#", "!", "№", "@", "$", "%", "^", "&", "*", "(", ")", "-", "+", ":", ";", "=", "'", "}", "~"
                                                                                                                            "?", "{", ">", "<", "]", "[", "|", ",", "\\", "\"", "\n", "\t", " ", "\r", "\f", "\b", "`", "."};
    QStringList listStrAllPathSplitSlash;
    QString getStrCombinedValidExtension() noexcept;
    void splitFilePath() noexcept;
    int checkCorrectnessDirName(QString dirName) noexcept;
    int checkCorrectnessFileName(QString fileName) noexcept;
    std::filesystem::path pathFileCryptText;
private:

public:
    BasicFileText(std::filesystem::path pathFile) noexcept;
};

class FileTextInData: public BasicFileText {
    public:
    FileTextInData(std::filesystem::path pathFile);
    void checkCorrecntessPath();
    QList <UnitChunchFile> getListUnitChunchFile();

};
class FileTextOutData: public BasicFileText{
    public:
    FileTextOutData(std::filesystem::path pathFile) noexcept;
    void checkCorrecntessPath();
    void writeListUnitChunchInFile(QList <UnitChunchFile> ListUnitChunchFile);


};
class ExceptionTextFile {
private:
    QString nameProgrammUnit;
    QString pathFile;
    QString msgExc;
public:
    ExceptionTextFile(QString PpathFile, QString PmsgExc, QString PnameProgrammUnit) noexcept;
    QString getPathFile() noexcept;
    QString getMsgExc() noexcept;
    QString getNameProgrammUnit() noexcept;
    void addMsgInbeginProgramUnit(QString addedMsg) noexcept;
};


#endif // FILEWORK_H
