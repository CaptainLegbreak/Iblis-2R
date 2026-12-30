// iblis: std:c++17
struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);           // +0x20
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60


struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;           // the top bit: the characters are in the local buffer
    char aBuffer[16];                           // 0x18

    __forceinline String_1400357E0() : nSize(0)
    {
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
    }
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
    String_1400357E0(const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    __forceinline char* end() { return pData + nSize; }
    __forceinline void push_back(char c)
    {
        const unsigned long long nNew = nSize + 1;
        reserve(nNew);
        *end() = c;
        pData[nNew] = 0;
        nSize = nNew;
    }
};


int sub_000000014144F570();   // 0x000000014144F570
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
// A log line that the build left out: only the level is asked for.
__forceinline void Trace()
{
    if (sub_000000014144F570())
        sub_000000014144F570();
}
struct Entry_141473160
{
    void* apData[5];
    ~Entry_141473160();   // 0x0000000141472430
};
struct Built_141473160
{
    bool bOk;                                   // 0x00
    Entry_141473160 tEntry;                     // 0x08
};
Built_141473160 sub_0000000141481250(void* pKey, int nKind);   // 0x0000000141481250
struct Table_141473160
{
    void operator=(Entry_141473160* pEntry);   // 0x0000000141472510
};
struct Clock_141472170
{
    virtual void Slot0();
    virtual long long* Now(long long* pn);
};
// The rules as they came: the text, the time and the header's mark.
struct Change_141472170
{
    String_1400357E0 tBody;                     // 0x00
    long long nTime;                            // 0x28
    String_1400357E0 tEtag;                     // 0x30

    __forceinline Change_141472170(const String_1400357E0& a, const long long& n, const String_1400357E0& b) : tBody(a.pData, a.nSize), nTime(n), tEtag(b.pData, b.nSize) {}
};
struct Listener_141472170
{
    virtual void Slot0();
    virtual void OnChange(const Change_141472170& t);
    virtual void Slot2();
    virtual void OnSame(const long long& nTime);
};
struct Rules_141472170
{
    char a00[0x18];
    int nKind;                                  // 0x18
    Clock_141472170* pClock;                    // 0x20
    char a28[0x18];
    Listener_141472170* pListener;              // 0x40
    char a48[0x60];
    String_1400357E0 tEtag;                     // 0xa8
    char aD0[8];
    char aTable[0x28];                          // 0xd8
    bool bReady;                                // 0x100
    long long nTime;                            // 0x108

    __forceinline void SetTime(const long long& n)
    {
        const bool bFirst = !bReady;
        nTime = n;
        if (bFirst)
            Trace();
        bReady = true;
    }
    bool sub_0000000141472170(int nStatus, const String_1400357E0& tMark, const String_1400357E0& tBody);
};

// Takes the server's answer to a request for the rules. Returns whether it was a good one.
// 0x0000000141472170
bool Rules_141472170::sub_0000000141472170(int nStatus, const String_1400357E0& tMark, const String_1400357E0& tBody)
{
    Trace();
    if (nStatus >= 200 && nStatus <= 299)
    {
        if (tMark.nSize)
        {
            Trace();
            tEtag.assign(tMark.pData, tMark.nSize);
        }
        else if (sub_000000014144F570() && sub_000000014144F570() <= 4)
            sub_0000000140B57020("Telemetry", 4, "<>", 0, "FlowControl: HTTP response header doesn't have an eTag.");
        Built_141473160 tBuilt = sub_0000000141481250(const_cast<String_1400357E0*>(&tBody), nKind);
        if (tBuilt.bOk)
        {
            Trace();
            reinterpret_cast<Table_141473160*>(aTable)->operator=(&tBuilt.tEntry);
            long long n;
            pClock->Now(&n);
            SetTime(n);
            Listener_141472170* const p = pListener;
            if (p)
                p->OnChange(Change_141472170(tBody, n, tMark));
        }
        return true;
    }
    if (nStatus == 304)
    {
        Trace();
        long long n;
        pClock->Now(&n);
        SetTime(n);
        if (pListener)
            pListener->OnSame(n);
        return true;
    }
    if (sub_000000014144F570() && sub_000000014144F570() <= 4)
        sub_0000000140B57020("Telemetry", 4, "<>", 0, "FlowControl: Rule fetch failure, HTTP status code %d", nStatus);
    return false;
}
