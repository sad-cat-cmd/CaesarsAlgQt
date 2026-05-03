#ifndef ENCRYPTIONALGORITHM_H
#define ENCRYPTIONALGORITHM_H
#include "filework.h"
#include <QThread>
#include <QHash>
#include <QCoreApplication>

struct ValuesOptionLineCmd {
public:
    QString mode;
    QString offset;
    std::filesystem::path pathInFile;
    std::filesystem::path pathOutFile;
};

class Alphabet {
private:
    int thisOfsset;
    QHash <QChar,int> indexCharHash;
    QStringList defaultChars {"а", "б", "в", "г", "д", "е", "ё", "ж", "з", "и", "й", "к", "л", "м", "н", "о", "п",
                             "р", "с", "т", "у", "ф", "х", "ц", "ч", "ш", "щ", "ъ", "ы", "ь", "э", "ю", "я",
                             " ", ".", ",",  "-", ":", ";", "!", "?", "\"",
                             "1", "2", "3", "4", "5", "6", "7", "8", "9", "0"};
    int getIndexChar (QChar & thisChar) noexcept;
    void buildIndexCharHash() noexcept;
public:
    Alphabet(int offset) noexcept;
    QChar getChar (QChar thisChar) noexcept;
};
class ExceptionInputValueOption : public std::exception {
    private:
    QString msgExc;
    QString nameOption;
    QString nameProgramUnit;
    public:
    ExceptionInputValueOption(QString PmsgExc, QString PnameOption, QString PnameProgramUnit) noexcept;
    QString getMsgExc() noexcept;
    QString getNameOption() noexcept;
    QString getNameProgramUnit() noexcept;
    void addMsgInbeginProgramUnit(QString addedMsg) noexcept;
};

class ChunchWorkThread : public QThread {
private:
    Alphabet * pAlphabet = nullptr;
    Q_OBJECT;
    UnitChunchFile &chunck;
    int offset;
public:
    ChunchWorkThread(UnitChunchFile &PChunck, int value);
    void run() override;
    ~ChunchWorkThread();
};

class CryptAlg
{
private:
    QList <ChunchWorkThread*> listChunckWorkThread;
    QList <UnitChunchFile> listUnitChunchFile;
    ValuesOptionLineCmd ** pValuesOptionLineCmd = nullptr;
    FileTextInData * pFileTextInData = nullptr;
    FileTextOutData * pFileTextOutData = nullptr;
    int offset;
    int codeOperation = 0;
    void decryptAndWriteOutFile();
    void cryptAndWriteOutFile();
public:
    CryptAlg(ValuesOptionLineCmd ** PpValuesOptionLineCmd);
    ~CryptAlg() noexcept;
    void initValueOption();
    void operation();
};
#endif // ENCRYPTIONALGORITHM_H
