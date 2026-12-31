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
struct Clock_141472170
{
    virtual void Slot0();
    virtual Time_141472170* Now(Time_141472170* p);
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
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct IRefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                        // 0x08
    volatile long nWeaks;                       // 0x0c

    __forceinline void WeakAddRef() { _InterlockedExchangeAdd(&nWeaks, 1); }
    __forceinline void WeakRelease()
    {
        if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
            DeleteThis();
    }
};
struct Callback;
struct WeakPtr
{
    Callback* pObject;                          // 0x00
    IRefCount* pRep;                            // 0x08

    __forceinline WeakPtr(const WeakPtr& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
            pRep->WeakAddRef();
    }
    __forceinline ~WeakPtr()
    {
        if (pRep)
            pRep->WeakRelease();
    }
};
// Asks the server for the rules.
struct Fetcher
{
    virtual void Slot0();
    virtual void Fetch(const String_1400357E0& tEtag, long long nSeconds, const WeakPtr& tDone);
};
// Says when to ask while something else sets the pace.
struct Pace
{
    virtual void Slot0();
    virtual bool IsActive();
    virtual void Slot2();
    virtual bool IsDue(const Time_141472170& nNow);
};
struct Rules_141472170
{
    char a00[8];
    const unsigned int* pnSeconds;              // 0x08
    char a10[8];
    int nKind;                                  // 0x18
    Clock_141472170* pClock;                    // 0x20
    char a28[8];
    Fetcher* pFetcher;                          // 0x30
    char a38[8];
    Listener_141472170* pListener;              // 0x40
    char a48[8];
    Pace* pPace;                                // 0x50
    char a58[8];
    WeakPtr tDone;                              // 0x60
    WeakPtr tPacedDone;                         // 0x70
    char a80[0x28];
    String_1400357E0 tEtag;                     // 0xa8
    Time_141472170 nChecked;                    // 0xd0
    char aTable[0x28];                          // 0xd8
    bool bReady;                                // 0x100
    Time_141472170 nTime;                       // 0x108
    bool bLoaded;                               // 0x110
    bool bOff;                                  // 0x111

    __forceinline void SetReady()
    {
        if (!bReady)
            Trace();
        bReady = true;
    }
    __forceinline Time_141472170 GetNow() const
    {
        Time_141472170 n;
        pClock->Now(&n);
        return n;
    }    __forceinline long long Elapsed(const Time_141472170 nWas) const { return GetNow().n - nWas.n; }
    void sub_0000000141471CB0();   // 0x0000000141471CB0
    void sub_0000000141471F10();
};

// Asks for the rules again when it is time to.
// 0x0000000141471F10
void Rules_141472170::sub_0000000141471F10()
{
    if (!bLoaded)
    {
        sub_0000000141471CB0();
        bLoaded = true;
    }
    if (bOff)
    {
        SetReady();
        return;
    }
    if (!pPace->IsActive())
    {
        if (Elapsed(nChecked) >= *pnSeconds * 1000000ll)
        {
            nChecked = GetNow();
            Trace();
            pFetcher->Fetch(tEtag, Elapsed(nTime) / 1000000, WeakPtr(tDone));
        }
    }
    else if (pPace->IsDue(GetNow()))
    {
        nChecked = GetNow();
        Trace();
        pFetcher->Fetch(tEtag, Elapsed(nTime) / 1000000, WeakPtr(tPacedDone));
    }
}
