// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    String_1400357E0(String_1400357E0&& t)
    {
        if (!t.bNotOwned)
        {
            pData = t.pData;
            nSize = t.nSize;
            nCapacity = t.nCapacity;
            bNotOwned = 0;
            t.pData = t.aBuffer;
            t.nSize = 0;
            t.nCapacity = 15;
            t.bNotOwned = 1;
            t.pData[0] = 0;
        }
        else
            sub_000000014005CDB0(this, t.pData, t.nSize);
    }
    ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    String_1400357E0() { pData = aBuffer; nSize = 0; nCapacity = 15; bNotOwned = 1; pData[0] = 0; }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    String_1400357E0& operator=(const String_1400357E0& t) { return assign(t.pData, t.nSize); }
    String_1400357E0& operator=(String_1400357E0&& t) { reinterpret_cast<String_14007A040*>(this)->MoveFrom(reinterpret_cast<String_14007A040&>(t)); return *this; }
};
struct Address_1412F65D0
{
    int nKind;                              // 0x00
    String_1400357E0 tText;                 // 0x08
    unsigned int nIPv4;                     // 0x30
    unsigned short nPort;                   // 0x34

    Address_1412F65D0() {}
    Address_1412F65D0(unsigned int nTheIPv4, unsigned short nThePort) : nKind(2), nIPv4(nTheIPv4), nPort(nThePort) {}
    Address_1412F65D0& operator=(Address_1412F65D0&& t)
    {
        nKind = t.nKind;
        tText = static_cast<String_1400357E0&&>(t.tText);
        nIPv4 = t.nIPv4;
        nPort = t.nPort;
        return *this;
    }
};
// One line of the server's record of who connected.
struct Entry_1412EBA20
{
    Address_1412F65D0 tAddress;            // 0x00
    Address_1412F65D0 tSecond;             // 0x38
    String_1400357E0 tText;                 // 0x70
    unsigned int nTime;                     // 0x98

    Entry_1412EBA20();   // 0x00000001412EBA20
};
struct Record_1412F65D0;
void sub_00000001412F3BE0(Record_1412F65D0* pRecord, Entry_1412EBA20* pEntry);   // 0x00000001412F3BE0
struct View_1412F65D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Handler_1412F65D0
{
    virtual void Slot0();
    virtual void OnData(Address_1412F65D0 tFrom, const char* pData, unsigned long long nSize);
};
struct Server_1412F65D0
{
    char unk0x000[0x248];
    Handler_1412F65D0* pHandler;           // 0x248
    char unk0x250[0x3C0 - 0x250];
    char tRecord[0x18];                     // 0x3C0
    bool bRecords;                          // 0x3D8
};
struct Closure_1412F65D0
{
    void* p00;                              // 0x00
    Server_1412F65D0* pServer;             // 0x08
};

// A packet came in: writes it down when the server keeps records, and hands it on.
// 0x00000001412F65D0
bool sub_00000001412F65D0(Closure_1412F65D0* pClosure, const unsigned int& nAddress, const unsigned short& nPort, const View_1412F65D0& tData)
{
    const unsigned int nFrom = nAddress;
    const unsigned short nFromPort = nPort;
    if (pClosure->pServer->bRecords)
    {
        Entry_1412EBA20 tEntry;
        tEntry.tSecond = Address_1412F65D0(nFrom, nFromPort);
        tEntry.tText.assign(tData.pData, tData.nSize);
        sub_00000001412F3BE0(reinterpret_cast<Record_1412F65D0*>(pClosure->pServer->tRecord), &tEntry);
    }
    if (!pClosure->pServer->pHandler)
        return false;
    pClosure->pServer->pHandler->OnData(Address_1412F65D0(nFrom, nFromPort), tData.pData, tData.nSize);
    return true;
}
