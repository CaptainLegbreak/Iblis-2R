// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    void reserve(unsigned long long nRequired);   // 0x000000014005CEC0
    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_140035890(const String_140035890& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
    String_140035890(String_140035890&& t)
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
            sub_000000014005CDA0(this, t.pData, t.nSize);
    }
    ~String_140035890()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
    String_140035890() { pData = aBuffer; nSize = 0; nCapacity = 15; bNotOwned = 1; pData[0] = 0; }
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    String_140035890& operator=(const String_140035890& t) { return assign(t.pData, t.nSize); }
    String_140035890& operator=(String_140035890&& t) { reinterpret_cast<String_140088E90*>(this)->MoveFrom(reinterpret_cast<String_140088E90&>(t)); return *this; }
};
struct Address_141384DA0
{
    int nKind;                              // 0x00
    String_140035890 tText;                 // 0x08
    unsigned int nIPv4;                     // 0x30
    unsigned short nPort;                   // 0x34

    Address_141384DA0() {}
    Address_141384DA0(unsigned int nTheIPv4, unsigned short nThePort) : nKind(2), nIPv4(nTheIPv4), nPort(nThePort) {}
    Address_141384DA0& operator=(Address_141384DA0&& t)
    {
        nKind = t.nKind;
        tText = static_cast<String_140035890&&>(t.tText);
        nIPv4 = t.nIPv4;
        nPort = t.nPort;
        return *this;
    }
};
// One line of the server's record of who connected.
struct Entry_14137A280
{
    Address_141384DA0 tAddress;            // 0x00
    Address_141384DA0 tSecond;             // 0x38
    String_140035890 tText;                 // 0x70
    unsigned int nTime;                     // 0x98

    Entry_14137A280();   // 0x000000014137A280
};
struct Record_141384DA0;
void sub_0000000141382430(Record_141384DA0* pRecord, Entry_14137A280* pEntry);   // 0x0000000141382430
struct View_141384DA0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Handler_141384DA0
{
    virtual void Slot0();
    virtual void OnData(Address_141384DA0 tFrom, const char* pData, unsigned long long nSize);
};
struct Server_141384DA0
{
    char unk0x000[0x248];
    Handler_141384DA0* pHandler;           // 0x248
    char unk0x250[0x3C0 - 0x250];
    char tRecord[0x18];                     // 0x3C0
    bool bRecords;                          // 0x3D8
};
struct Closure_141384DA0
{
    void* p00;                              // 0x00
    Server_141384DA0* pServer;             // 0x08
};

// A packet came in: writes it down when the server keeps records, and hands it on.
// 0x0000000141384DA0
bool sub_0000000141384DA0(Closure_141384DA0* pClosure, const unsigned int& nAddress, const unsigned short& nPort, const View_141384DA0& tData)
{
    const unsigned int nFrom = nAddress;
    const unsigned short nFromPort = nPort;
    if (pClosure->pServer->bRecords)
    {
        Entry_14137A280 tEntry;
        tEntry.tSecond = Address_141384DA0(nFrom, nFromPort);
        tEntry.tText.assign(tData.pData, tData.nSize);
        sub_0000000141382430(reinterpret_cast<Record_141384DA0*>(pClosure->pServer->tRecord), &tEntry);
    }
    if (!pClosure->pServer->pHandler)
        return false;
    pClosure->pServer->pHandler->OnData(Address_141384DA0(nFrom, nFromPort), tData.pData, tData.nSize);
    return true;
}
