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
// Microseconds since the clock's start.
struct Time_141472170
{
    long long n;                                // 0x00
};
__forceinline long long SecondsBetween(const Time_141472170& a, const Time_141472170& b) { return (b.n - a.n) / 1000000; }
struct Clock_141472170
{
    virtual void Slot0();
    virtual Time_141472170 Now();
};
// The rules as they came: the text, the time and the header's mark.
struct Change_141472170
{
    String_1400357E0 tBody;                     // 0x00
    Time_141472170 nTime;                       // 0x28
    String_1400357E0 tEtag;                     // 0x30

    __forceinline Change_141472170() {}
    __forceinline Change_141472170(const String_1400357E0& a, const Time_141472170& n, const String_1400357E0& b) : tBody(a.pData, a.nSize), nTime(n), tEtag(b.pData, b.nSize) {}
};
struct Saved_141471CB0
{
    bool bThere;                                // 0x00
    Change_141472170 t;                         // 0x08
};
struct Listener_141472170
{
    virtual void Slot0();
    virtual void OnChange(const Change_141472170& t);
    virtual Saved_141471CB0 Load();
    virtual void OnSame(const Time_141472170& nTime);
};
struct Rules_141472170
{
    char a00[8];
    const unsigned int* pnSeconds;              // 0x08
    char a10[8];
    int nKind;                                  // 0x18
    Clock_141472170* pClock;                    // 0x20
    char a28[0x18];
    Listener_141472170* pListener;              // 0x40
    char a48[0x60];
    String_1400357E0 tEtag;                     // 0xa8
    Time_141472170 nChecked;                    // 0xd0
    char aTable[0x28];                          // 0xd8
    bool bReady;                                // 0x100
    Time_141472170 nTime;                       // 0x108

    __forceinline void SetTime(const Time_141472170& n)
    {
        const bool bFirst = !bReady;
        nTime = n;
        if (bFirst)
            Trace();
        bReady = true;
    }
    void sub_0000000141471CB0();
};

// Takes the rules that were kept from the last run, if they are recent enough.
// 0x0000000141471CB0
void Rules_141472170::sub_0000000141471CB0()
{
    if (!pListener)
    {
        Trace();
        return;
    }
    Trace();
    const Saved_141471CB0& tSaved = pListener->Load();
    if (tSaved.bThere)
    {
        String_1400357E0 tNewEtag;
        String_1400357E0 tBody;
        tNewEtag.assign(tSaved.t.tEtag.pData, tSaved.t.tEtag.nSize);
        const Time_141472170 nWas = tSaved.t.nTime;
        tBody.assign(tSaved.t.tBody.pData, tSaved.t.tBody.nSize);
        Trace();
        Built_141473160 tBuilt = sub_0000000141481250(&tBody, nKind);
        if (tBuilt.bOk)
        {
            const Time_141472170 nNow = pClock->Now();
            if (SecondsBetween(nWas, nNow) < *pnSeconds)
            {
                Trace();
                tEtag.assign(tNewEtag.pData, tNewEtag.nSize);
                reinterpret_cast<Table_141473160*>(aTable)->operator=(&tBuilt.tEntry);
                nChecked = nWas;
                SetTime(nWas);
            }
            else
                Trace();
        }
    }
}
