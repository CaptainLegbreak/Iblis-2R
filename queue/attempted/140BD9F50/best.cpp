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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_1400357E0(const String_1400357E0& tOther)
    {
        sub_000000014005CDB0(this, tOther.pData, tOther.nSize);
    }
    bool IsEmpty() const { return nSize == 0; }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

extern void* g_00000001416D21B0[];   // 0x00000001416D21B0
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern unsigned long long g_00000001418AFBF8;   // 0x00000001418AFBF8

// A small id message, built and dropped for each entry.
struct IdMessage_140BD9F50
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned int nId;                       // 0x18

    IdMessage_140BD9F50()
    {
        // the vtable store is dead (the destructor stores it again) and left out
        pMetadata = nullptr;
        nCachedSize = 0;
        aHasBits[0] = 0;
    }
    ~IdMessage_140BD9F50()
    {
        pVtbl = g_00000001416DE3E8;
        sub_0000000140A02FE0(&pMetadata);
    }
    void SetId(unsigned int n)
    {
        aHasBits[0] |= 1;
        nId = n;
    }
};

struct Account_140BD9F50
{
    char pad00[0x18];
    unsigned long long nId;                 // 0x18
    String_1400357E0* pName;                // 0x20
    String_1400357E0* pFullName;            // 0x28

    const String_1400357E0& Name() const { return *pName; }
    const String_1400357E0& FullName() const { return *pFullName; }
    const String_1400357E0& Text() const { return FullName().IsEmpty() ? Name() : FullName(); }
};

struct Entry_140BD9F50;
extern Entry_140BD9F50* g_0000000141D20A28;   // 0x0000000141D20A28
// iblis: differs this unit's name for the message type (0x14114F550's Message_14114F550)

struct Entry_140BD9F50
{
    virtual void Destroy(int nFlags);
    char pad08[0x10];
    unsigned long long nId;                 // 0x18
    Account_140BD9F50* pFirst;              // 0x20
    Account_140BD9F50* pSecond;             // 0x28
    char pad30[0x30];

    const Account_140BD9F50& First() const { return pFirst ? *pFirst : *g_0000000141D20A28->pFirst; }
    const Account_140BD9F50& Second() const { return pSecond ? *pSecond : *g_0000000141D20A28->pSecond; }
};

struct EntryList_140BD9F50
{
    Entry_140BD9F50* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    EntryList_140BD9F50() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~EntryList_140BD9F50()
    {
        for (Entry_140BD9F50 *p = pData, *pEnd = pData + nSize; p != pEnd; ++p)
            p->Destroy(0);
        if (!(nCapacity & 0x8000000000000000))
        {
            Entry_140BD9F50* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Row_140BD9F50
{
    String_1400357E0 tFirst;                // 0x00
    String_1400357E0 tSecond;               // 0x28
    int nKind;                              // 0x50
    unsigned long long n58;                 // 0x58
    unsigned long long n60;                 // 0x60

    Row_140BD9F50(const String_1400357E0& a, const String_1400357E0& b, int nK, unsigned long long c, unsigned long long d)
        : tFirst(a), tSecond(b), nKind(nK), n58(c), n60(d)
    {
    }
};

struct Array_140BDB3A0;
void sub_0000000140BDB3A0(Array_140BDB3A0* pThis, unsigned long long nRequired);   // 0x0000000140BDB3A0
struct Rows_140BD9F50
{
    Row_140BD9F50* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void EmplaceBack(const String_1400357E0& a, const String_1400357E0& b, int nK, unsigned long long c, unsigned long long d)
    {
        if (nSize == nCapacity)
            sub_0000000140BDB3A0((Array_140BDB3A0*)this, nCapacity + 1);
        new (pData + nSize) Row_140BD9F50(a, b, nK, c, d);
        ++nSize;
    }
};

struct Service_140BD9F50
{
    char pad00[0x390];
    void* pState;                           // 0x390
    char aLock[8];                          // 0x398
};

struct Callable_140BD9F50
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(void* pState);
};

struct Closure_140BD9F50
{
    Service_140BD9F50* pService;            // 0x00
    EntryList_140BD9F50* pList;             // 0x08
};

struct Function_140BD9F50
{
    unsigned long long aWords[5];           // 0x00

    Function_140BD9F50(const Closure_140BD9F50& t)
    {
        *(Closure_140BD9F50*)&aWords[1] = t;
        aWords[0] = (unsigned long long)g_00000001416D21B0;
    }
    Callable_140BD9F50* Get()
    {
        return (*(const unsigned char*)aWords & 1) ? (Callable_140BD9F50*)(aWords[0] & ~1ULL) : (Callable_140BD9F50*)this;
    }
    ~Function_140BD9F50()
    {
        Callable_140BD9F50* p = Get();
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct TypeNode_140BD9F50
{
    TypeNode_140BD9F50* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
    Service_140BD9F50* pValue;              // 0x10
};

struct Client_140BD9F50
{
    char pad00[0x38];
    unsigned long long nBuckets;            // 0x38
    TypeNode_140BD9F50** ppBuckets;         // 0x40

    Service_140BD9F50* Find(const unsigned long long& nKey) const
    {
        const unsigned long long nMask = nBuckets - 1;
        unsigned long long h = nKey ^ (nKey >> 33);
        h *= 0xFF51AFD7ED558CCDULL;
        h ^= h >> 33;
        h *= 0xC4CEB9FE1A85EC53ULL;
        h ^= h >> 33;
        TypeNode_140BD9F50* p = ppBuckets[nMask & h];
        for (;;)
        {
            if (nKey == p->nKey)
                break;
            p = p->pNext;
        }
        return p->pValue;
    }
};

inline void Visit_140BD9F50(Service_140BD9F50* pService, Function_140BD9F50&& tFunction)
{
    AcquireSRWLockExclusive((_RTL_SRWLOCK*)pService->aLock);
    tFunction.Get()->Invoke(pService->pState);
    ReleaseSRWLockExclusive((_RTL_SRWLOCK*)pService->aLock);
}

// 0x0000000140BD9F50
void sub_0000000140BD9F50(Client_140BD9F50** ppClient, Rows_140BD9F50* pRows)
{
    Client_140BD9F50* pClient = *ppClient;
    if (!pClient)
        return;

    Service_140BD9F50* pService = pClient->Find(g_00000001418AFBF8);
    EntryList_140BD9F50 tList;
    Closure_140BD9F50 tClosure = { pService, &tList };
    Visit_140BD9F50(pService, Function_140BD9F50(tClosure));

    for (Entry_140BD9F50* p = tList.pData; p != tList.pData + tList.nSize; ++p)
    {
        IdMessage_140BD9F50 tId;
        tId.SetId((unsigned int)p->First().nId);
        int nKind = p->First().FullName().IsEmpty() ? 1 : 2;
        pRows->EmplaceBack(p->Second().FullName().IsEmpty() ? p->Second().Name() : p->Second().FullName(), p->First().FullName().IsEmpty() ? p->First().Name() : p->First().FullName(), nKind, p->nId, p->First().nId);
    }
}
