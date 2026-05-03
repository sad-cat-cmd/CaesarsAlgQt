#include "encryptionalgorithm.h"

ExceptionInputValueOption::ExceptionInputValueOption(QString PmsgExc, QString PnameOption, QString PnameProgramUnit) noexcept
    : msgExc(PmsgExc), nameOption(PnameOption), nameProgramUnit(PnameProgramUnit)
{}
QString ExceptionInputValueOption::getMsgExc() noexcept
{
    return msgExc;
}
QString ExceptionInputValueOption::getNameOption() noexcept
{
    return nameOption;
}
QString ExceptionInputValueOption::getNameProgramUnit() noexcept
{
    return nameProgramUnit;
}
void ExceptionInputValueOption::addMsgInbeginProgramUnit(QString addedMsg) noexcept
{
    QString newString = addedMsg + "->" + nameProgramUnit;
    nameProgramUnit = newString;
}

int Alphabet::getIndexChar(QChar & thisChar) noexcept
{
    return indexCharHash.value(thisChar, -1);
}

Alphabet::Alphabet(int offset) noexcept : thisOfsset(offset)
{
    buildIndexCharHash();
}
QChar Alphabet::getChar(QChar thisChar) noexcept
{
    int thisCharIndex = getIndexChar(thisChar);
    if (thisCharIndex == -1) {
        thisCharIndex = 39;
    }
    int newCharIndex = (thisCharIndex + thisOfsset) % defaultChars.size();
    if (newCharIndex < 0) {newCharIndex += defaultChars.size();}
    return indexCharHash.key(newCharIndex);
    //return defaultChars[newCharIndex];
}
void Alphabet::buildIndexCharHash() noexcept
{
    for (int i = 0; i < defaultChars.size(); i++) {
        indexCharHash[defaultChars[i][0]] = i;
    }
}

ChunchWorkThread::ChunchWorkThread(UnitChunchFile &PChunck, int value) : QThread(nullptr), chunck(PChunck), offset(value)
{}
void ChunchWorkThread::run()
{
    pAlphabet = new Alphabet(offset);
    for (int i = 0; i < chunck.buffer.length(); i++) {
        chunck.buffer[i] = pAlphabet->getChar(chunck.buffer[i]);
    }
}
ChunchWorkThread::~ChunchWorkThread()
{
    if (pAlphabet != nullptr) {
        delete pAlphabet;
        pAlphabet = nullptr;
    }
}
CryptAlg::CryptAlg(ValuesOptionLineCmd ** PpValuesOptionLineCmd)
    : pValuesOptionLineCmd(PpValuesOptionLineCmd)
{}
void CryptAlg::initValueOption() {
    QString namePogramUnit = "CryptAlg::initValueOption()";
    if (!(*pValuesOptionLineCmd)->mode.compare( "crypt") and !(*pValuesOptionLineCmd)->mode.compare( "decrypt")) {throw ExceptionInputValueOption("--mode/-m",
                                                                                                                                                  "Error: The value is not equal to encrypt or decrypt" ,
                                                                                                                                                  namePogramUnit);}
    if ((*pValuesOptionLineCmd)->mode.compare( "crypt")) {
        codeOperation = 1;
    }
    if ((*pValuesOptionLineCmd)->mode.compare("decrypt")) {
        codeOperation = 2;
    }
    bool flagOkoperation;
    offset = (*pValuesOptionLineCmd)->offset.toInt(&flagOkoperation);
    if (!flagOkoperation) {throw ExceptionInputValueOption("--shift/-s",
                                                           "Error: The value is uncorrectable. ",
                                                           namePogramUnit);}
    pFileTextInData = new FileTextInData((*pValuesOptionLineCmd)->pathInFile);
    pFileTextOutData = new FileTextOutData((*pValuesOptionLineCmd)->pathOutFile);

    try {
        pFileTextInData->checkCorrecntessPath();
    }
    catch (ExceptionTextFile & exc) {
        exc.addMsgInbeginProgramUnit(namePogramUnit);
        throw exc;
    }
    try {
        pFileTextOutData->checkCorrecntessPath();
    }
    catch (ExceptionTextFile & exc) {
        exc.addMsgInbeginProgramUnit(namePogramUnit);
        throw exc;
    }
}
void CryptAlg::operation() {
    int result;
    if (codeOperation == 1) {
        try {
            cryptAndWriteOutFile();
        }
        catch (ExceptionTextFile & exc) {
            exc.addMsgInbeginProgramUnit("CryptAlg::operation()->");
            throw exc;
        }
    }
    else {
        try {
            decryptAndWriteOutFile();
        }
        catch (ExceptionTextFile & exc) {
            exc.addMsgInbeginProgramUnit("CryptAlg::operation()->");
            throw exc;
        }
    }
}
void CryptAlg::cryptAndWriteOutFile()
{
    //QCoreApplication *app = QCoreApplication::instance();
    listUnitChunchFile = pFileTextInData->getListUnitChunchFile();

    for (int i = 0; i < listUnitChunchFile.size(); i++) {
        ChunchWorkThread * newChunchWorkThread = new ChunchWorkThread(listUnitChunchFile[i], offset);
        listChunckWorkThread.append(newChunchWorkThread);
        newChunchWorkThread->start();
    }
    for (int i = 0; i < listChunckWorkThread.size(); i++) {
        listChunckWorkThread[i]->wait();
    }
    try {
        pFileTextOutData->writeListUnitChunchInFile(listUnitChunchFile);
    }
    catch (ExceptionTextFile & exc) {
        exc.addMsgInbeginProgramUnit("CryptAlg::cryptAndWriteOutFile()->");
        throw exc;
    }
    return;
}
void CryptAlg::decryptAndWriteOutFile()
{
    int thisOffset = 0 - offset;
    for (int i = 0; i < listUnitChunchFile.size(); i++) {
        ChunchWorkThread * newChunchWorkThread = new ChunchWorkThread(listUnitChunchFile[i], thisOffset);
        listChunckWorkThread.append(newChunchWorkThread);
        newChunchWorkThread->start();
    }
    for (int i = 0; i < listChunckWorkThread.count(); i++) {
        listChunckWorkThread[i]->wait();
    }
    try {
        pFileTextOutData->writeListUnitChunchInFile(listUnitChunchFile);
    }
    catch (ExceptionTextFile & exc) {
        exc.addMsgInbeginProgramUnit("CryptAlg::decryptAndWriteOutFile()->");
        throw exc;
    }
    return;
}
CryptAlg::~CryptAlg() noexcept{
    for (int i = 0; i < listChunckWorkThread.size(); i++) {
        if (listChunckWorkThread.at(i) != nullptr) {
            delete listChunckWorkThread.at(i);
        }
    }
    if (pFileTextInData != nullptr) {
        delete pFileTextInData;
        pFileTextInData = nullptr;
    }
    if (pFileTextOutData != nullptr) {
        delete pFileTextOutData;
        pFileTextOutData = nullptr;
    }
}
