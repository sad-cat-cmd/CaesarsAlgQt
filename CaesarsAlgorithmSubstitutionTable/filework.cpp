#include "filework.h"

UnitChunchFile::UnitChunchFile(QString & buf) noexcept:
    buffer(buf)
{}

ExceptionTextFile::ExceptionTextFile(QString PpathFile, QString PmsgExc, QString PnameProgrammUnit) noexcept :
    pathFile(PpathFile), msgExc(PmsgExc), nameProgrammUnit(PnameProgrammUnit)
{}
QString ExceptionTextFile::getPathFile() noexcept
{
    return pathFile;
}
QString ExceptionTextFile::getMsgExc() noexcept
{
    return msgExc;
}
QString ExceptionTextFile::getNameProgrammUnit() noexcept
{
    return nameProgrammUnit;
}
void ExceptionTextFile::addMsgInbeginProgramUnit(QString addedMsg) noexcept
{
    QString newStr = addedMsg + "->" + nameProgrammUnit;
    nameProgrammUnit = newStr;
}

BasicFileText::BasicFileText(std::filesystem::path pathFile) noexcept :
    pathFileCryptText(pathFile)
{
    splitFilePath();
}
QString BasicFileText::getStrCombinedValidExtension() noexcept
{
    QString CombinedStr;
    for (int i = 0; i < listValidExtension.size(); i++) {
        CombinedStr += listValidExtension[i] + ", ";
    }
    return CombinedStr;
}
void BasicFileText::splitFilePath () noexcept
{
    QString strAllPath = QString::fromStdString(pathFileCryptText.string());
    listStrAllPathSplitSlash = strAllPath.split("/");
}
int BasicFileText::checkCorrectnessDirName(QString dirName) noexcept
{
    if (dirName.isEmpty()) {return 1;}
    for (int i = 0; i < listInvalidSymbol.size(); i++) {
        if (dirName.contains(listInvalidSymbol[i])) {return 2;}
    }
    return 0;
}
int BasicFileText::checkCorrectnessFileName(QString fileName) noexcept
{
    if (fileName.isEmpty()) {return 1;}
    int lastDotIndex = fileName.lastIndexOf('.');
    if (lastDotIndex == -1 || lastDotIndex == fileName.length() - 1) {return 2;}
    QString thisExtension = fileName.mid(lastDotIndex + 1);
    QString fileNameWithoutExtension = fileName.mid(0, lastDotIndex);
    bool flagTrueExctension = false;
    for (int i = 0; i < listValidExtension.size(); i++) {
        if (thisExtension.compare(listValidExtension[i])) {
            flagTrueExctension = true;
            break;
        }
    }
    if (!flagTrueExctension) { return 3;}
    for (int i = 0; i < listInvalidSymbol.size(); i++) {
        if (fileName.contains(listInvalidSymbol[i])) {return 4;}
    }
    return 0;
}

FileTextInData::FileTextInData(std::filesystem::path pathFile) : BasicFileText(pathFile)
{}
void FileTextInData::checkCorrecntessPath()
{
    QString nameProgrammUnit = "FileCryptText::CheckCorrecntessPath";
    if (!std::filesystem::exists(pathFileCryptText)){
        throw ExceptionTextFile(QString::fromStdString(pathFileCryptText.string()),
                                             "Файл, заданный данным путем не существует и не может быть открыт, попробуйте ввсети другое имя",
                                             nameProgrammUnit);
    }
    QFile fileForRead(QString::fromStdString(pathFileCryptText.string()));
    if (fileForRead.open(QIODevice::ReadOnly)) {
        QString prevString = fileForRead.readLine();
        if (prevString.isEmpty()) {
            fileForRead.close();
            throw ExceptionTextFile(QString::fromStdString(pathFileCryptText.string()),
                                        "Файл, заданный данным путем или пуст, или первая его строка пуста.",
                                        nameProgrammUnit);
        }
        fileForRead.close();
    }
    else {
        throw ExceptionTextFile(QString::fromStdString(pathFileCryptText.string()),
                                     "Не удается открыть файл, заданный этим путем",
                                     nameProgrammUnit);
    }
    int localIndex = 0;
    int result_operation = 0;
    while (true) {
        if (localIndex == listStrAllPathSplitSlash.size() - 1) {
            result_operation = checkCorrectnessFileName(listStrAllPathSplitSlash[localIndex]);
            switch (result_operation) {
            case 0:
                return;
            case 1:
                throw ExceptionTextFile(QString::fromStdString(pathFileCryptText.string()),
                                             " # Имя данного файла пусто # ",
                                             nameProgrammUnit);
                break;
            case 2:
                throw ExceptionTextFile(QString::fromStdString(pathFileCryptText.string()),
                                             " # В данном имени файла не задано расширение # ",
                                             nameProgrammUnit);
                break;
            case 3:
                throw ExceptionTextFile(QString::fromStdString(pathFileCryptText.string()),
                                             " # В имени файла встретилось расширение, не сооответсвующее верному. Пример корректных расширений :" + getStrCombinedValidExtension() + " # ",
                                             nameProgrammUnit);
                break;
            case 4:
                throw ExceptionTextFile(QString::fromStdString(pathFileCryptText.string()),
                                                 " В имени файла встретился недопустимый символ",
                                                 nameProgrammUnit);
            default:
                break;
            }
        }
        else {
            result_operation = checkCorrectnessDirName(listStrAllPathSplitSlash[localIndex]);
            switch (result_operation) {
            case 0:
                localIndex++;
                break;
            case 1:
                throw ExceptionTextFile (QString::fromStdString(pathFileCryptText.string()),
                                             " # В заданном пути встретилась директория с пустым именем # ",
                                             nameProgrammUnit);
                break;
            case 2:
                throw ExceptionTextFile (QString::fromStdString(pathFileCryptText.string()),
                                             " # В заданном пути встретилась директория с именем, содержащим недопустимый символ # ",
                                             nameProgrammUnit);
                break;
            default:
                break;
            }
        }
    }
    return;
}
QList <UnitChunchFile> FileTextInData::getListUnitChunchFile()
{
    QList <UnitChunchFile> returnedList;
    QString nameProgrammUnit = "FileTextInData::getListUnitChunchFile";
    QFile fileForRead(QString::fromStdString(pathFileCryptText.string()));
    if (fileForRead.open(QIODevice::ReadOnly)) {
        QTextStream textStream(&fileForRead);
        while (!textStream.atEnd()) {
            QString tempStr = textStream.read(1024);
            returnedList.push_back(tempStr);
            //listUnitChunchFile.push_back(textStream.read(1024));
        }
    }
    else {
        throw ExceptionTextFile(QString::fromStdString(pathFileCryptText.string()),
                                     "Не удается открыть файл",
                                     nameProgrammUnit);
    }
    return returnedList;
}

FileTextOutData::FileTextOutData(std::filesystem::path pathFile) noexcept: BasicFileText(pathFile)
{}
void FileTextOutData::checkCorrecntessPath()
{
    QString nameProgrammUnit = "FileTextOutData::CheckCorrecntessPath";
        int localIndex = 0;
        int result_operation = 0;
        while (true) {
            if (localIndex == listStrAllPathSplitSlash.size() - 1) {
                result_operation = checkCorrectnessFileName(listStrAllPathSplitSlash[localIndex]);
                if (result_operation) { throw ExceptionTextFile(QString::fromStdString(pathFileCryptText.string()),
                                        " # Имя данного файла пусто # ",
                                        nameProgrammUnit); }
                switch (result_operation) {
                case 0:
                    return;
                case 1:
                    throw ExceptionTextFile(QString::fromStdString(pathFileCryptText.string()),
                                                 " # Имя данного файла пусто # ",
                                                 nameProgrammUnit);
                    break;
                case 2:
                    throw ExceptionTextFile(QString::fromStdString(pathFileCryptText.string()),
                                                 " # В данном имени файла не задано расширение # ",
                                                 nameProgrammUnit);
                    break;
                case 3:
                    throw ExceptionTextFile(QString::fromStdString(pathFileCryptText.string()),
                                                 " # В имени файла встретилось расширение, не сооответсвующее верному. Пример корректных расширений :" + getStrCombinedValidExtension() + " # ",
                                                 nameProgrammUnit);
                    break;
                case 4:
                    throw ExceptionTextFile(QString::fromStdString(pathFileCryptText.string()),
                                                 " В имени файла встретился недопустимый символ",
                                                 nameProgrammUnit);
                default:
                    break;
                }
                break;
            }
            else {
                result_operation = checkCorrectnessDirName(listStrAllPathSplitSlash[localIndex]);
                switch (result_operation) {
                case 0:
                    localIndex++;
                    break;
                case 1:
                    throw ExceptionTextFile (QString::fromStdString(pathFileCryptText.string()),
                                                 " # В заданном пути встретилась директория с пустым именем # ",
                                                 nameProgrammUnit);
                    break;
                case 2:
                    throw ExceptionTextFile (QString::fromStdString(pathFileCryptText.string()),
                                                 " # В заданном пути встретилась директория с именем, содержащим недопустимый символ # ",
                                                 nameProgrammUnit);
                    break;
                default:
                    break;
                }
            }
        }
        return;
}
void FileTextOutData::writeListUnitChunchInFile(QList <UnitChunchFile> ListUnitChunchFile)
{
    QString nameProgrammUnit = "FileTextOutData::writeListUnitChunchInFile";
    QFile fileForWrite (QString::fromStdString(pathFileCryptText.string()));
    if (fileForWrite.open(QIODevice::WriteOnly)) {
        QTextStream textStream(&fileForWrite);
        for (int i = 0; i < ListUnitChunchFile.size() ; i++) {
            textStream << ListUnitChunchFile.at(i).buffer;
        }
    }
    else {
        throw ExceptionTextFile(QString::fromStdString(pathFileCryptText.string()),
                                         "Не удается открыть файл",
                                         nameProgrammUnit);
    }
}
