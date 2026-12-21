// Collects the presence entries of the client's friends service: asks the service (under its lock) for its message
// list, then adds a row for each message: account text, game-account text, kind and the two ids.
struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_140035890(const String_140035890& tOther)
    {
        sub_000000014005CDA0(this, tOther.pData, tOther.nSize);
    }
    bool IsEmpty() const { return nSize == 0; }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

extern void* g_00000001417BF8C0[];   // 0x00000001417BF8C0
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern unsigned long long g_000000014199EB28;   // 0x000000014199EB28

// A small id message, built and dropped for each entry.
struct IdMessage_140C55350
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned int nId;                       // 0x18

    IdMessage_140C55350()
    {
        // the vtable store is dead (the destructor stores it again) and left out
        pMetadata = nullptr;
        nCachedSize = 0;
        aHasBits[0] = 0;
    }
    ~IdMessage_140C55350()
    {
        pVtbl = g_00000001417CBD98;
        sub_0000000140A7CCF0(&pMetadata);
    }
    void SetId(unsigned int n)
    {
        aHasBits[0] |= 1;
        nId = n;
    }
};

struct Account_140C55350
{
    char pad00[0x18];
    unsigned long long nId;                 // 0x18
    String_140035890* pName;                // 0x20
    String_140035890* pFullName;            // 0x28

    const String_140035890& Name() const { return *pName; }
    const String_140035890& FullName() const { return *pFullName; }
    const String_140035890& Text() const { return FullName().IsEmpty() ? Name() : FullName(); }
};

struct Entry_140C55350;
extern Entry_140C55350* g_0000000141E0FBF0;   // 0x0000000141E0FBF0
// iblis: differs this unit's name for the message type (0x1411D3D20's Message_1411D3D20)

struct Entry_140C55350
{
    virtual void Destroy(int nFlags);
    char pad08[0x10];
    unsigned long long nId;                 // 0x18
    Account_140C55350* pFirst;              // 0x20
    Account_140C55350* pSecond;             // 0x28
    char pad30[0x30];

    const Account_140C55350& First() const { return pFirst ? *pFirst : *g_0000000141E0FBF0->pFirst; }
    const Account_140C55350& Second() const { return pSecond ? *pSecond : *g_0000000141E0FBF0->pSecond; }
};

struct EntryList_140C55350
{
    Entry_140C55350* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    EntryList_140C55350() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~EntryList_140C55350()
    {
        for (Entry_140C55350 *p = pData, *pEnd = pData + nSize; p != pEnd; ++p)
            p->Destroy(0);
        if (!(nCapacity & 0x8000000000000000))
        {
            Entry_140C55350* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Row_140C55350
{
    String_140035890 tFirst;                // 0x00
    String_140035890 tSecond;               // 0x28
    int nKind;                              // 0x50
    unsigned long long n58;                 // 0x58
    unsigned long long n60;                 // 0x60

    Row_140C55350(const String_140035890& a, const String_140035890& b, int nK, unsigned long long c, unsigned long long d)
        : tFirst(a), tSecond(b), nKind(nK), n58(c), n60(d)
    {
    }
};

struct Array_140C567A0;
void sub_0000000140C567A0(Array_140C567A0* pThis, unsigned long long nRequired);   // 0x0000000140C567A0
struct Rows_140C55350
{
    Row_140C55350* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void EmplaceBack(const String_140035890& a, const String_140035890& b, int nK, unsigned long long c, unsigned long long d)
    {
        if (nSize == nCapacity)
            sub_0000000140C567A0((Array_140C567A0*)this, nCapacity + 1);
        new (pData + nSize) Row_140C55350(a, b, nK, c, d);
        ++nSize;
    }
};

struct Service_140C55350
{
    char pad00[0x390];
    void* pState;                           // 0x390
    char aLock[8];                          // 0x398
};

struct Callable_140C55350
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(void* pState);
};

struct Closure_140C55350
{
    Service_140C55350* pService;            // 0x00
    EntryList_140C55350* pList;             // 0x08
};

struct Function_140C55350
{
    unsigned long long aWords[5];           // 0x00

    Function_140C55350(const Closure_140C55350& t)
    {
        *(Closure_140C55350*)&aWords[1] = t;
        aWords[0] = (unsigned long long)g_00000001417BF8C0;
    }
    Callable_140C55350* Get()
    {
        return (*(const unsigned char*)aWords & 1) ? (Callable_140C55350*)(aWords[0] & ~1ULL) : (Callable_140C55350*)this;
    }
    ~Function_140C55350()
    {
        Callable_140C55350* p = Get();
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct TypeNode_140C55350
{
    TypeNode_140C55350* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
    Service_140C55350* pValue;              // 0x10
};

struct Client_140C55350
{
    char pad00[0x38];
    unsigned long long nBuckets;            // 0x38
    TypeNode_140C55350** ppBuckets;         // 0x40

    Service_140C55350* Find(const unsigned long long& nKey) const
    {
        const unsigned long long nMask = nBuckets - 1;
        unsigned long long h = nKey ^ (nKey >> 33);
        h *= 0xFF51AFD7ED558CCDULL;
        h ^= h >> 33;
        h *= 0xC4CEB9FE1A85EC53ULL;
        h ^= h >> 33;
        TypeNode_140C55350* p = ppBuckets[nMask & h];
        for (;;)
        {
            if (nKey == p->nKey)
                break;
            p = p->pNext;
        }
        return p->pValue;
    }
};

inline void Visit_140C55350(Service_140C55350* pService, Function_140C55350&& tFunction)
{
    AcquireSRWLockExclusive((_RTL_SRWLOCK*)pService->aLock);
    tFunction.Get()->Invoke(pService->pState);
    ReleaseSRWLockExclusive((_RTL_SRWLOCK*)pService->aLock);
}

// 0x0000000140C55350
void sub_0000000140C55350(Client_140C55350** ppClient, Rows_140C55350* pRows)
{
    Client_140C55350* pClient = *ppClient;
    if (!pClient)
        return;

    Service_140C55350* pService = pClient->Find(g_000000014199EB28);
    EntryList_140C55350 tList;
    Closure_140C55350 tClosure = { pService, &tList };
    Visit_140C55350(pService, Function_140C55350(tClosure));

    for (Entry_140C55350* p = tList.pData; p != tList.pData + tList.nSize; ++p)
    {
        IdMessage_140C55350 tId;
        tId.SetId((unsigned int)p->First().nId);
        int nKind = p->First().FullName().IsEmpty() ? 1 : 2;
        pRows->EmplaceBack(p->Second().FullName().IsEmpty() ? p->Second().Name() : p->Second().FullName(), p->First().FullName().IsEmpty() ? p->First().Name() : p->First().FullName(), nKind, p->nId, p->First().nId);
    }
}
