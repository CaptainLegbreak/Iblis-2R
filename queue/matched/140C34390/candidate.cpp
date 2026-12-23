extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Member_1404D54C0
{
    void* aData[0x58 / 8];

    Member_1404D54C0(const Member_1404D54C0& other);   // 0x00000001404D54C0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014178E910[];   // 0x000000014178E910

struct Shared_140C34390
{
    char unk0x00[0x0C];
    volatile long nRefs;                    // 0x0C
};

struct Bound_140C34390
{
    unsigned long long nId;                 // 0x00
    Shared_140C34390* pShared;              // 0x08
    unsigned long long nValue;              // 0x10
    unsigned long long aText[5];            // 0x18
    bool aFlags[4];                         // 0x40
    Member_1404D54C0 tFirst;                // 0x48
    Member_1404D54C0 tSecond;               // 0xA0
    bool bLast;                             // 0xF8
};
struct Event140C34390
{
    void** pVTable;                         // 0x00
    Bound_140C34390 tBound;                 // 0x08
};

__forceinline void CopyBound_140C34390(Bound_140C34390* pTo, const Bound_140C34390* pFrom)
{
    pTo->nId = pFrom->nId;
    Shared_140C34390* pShared = pFrom->pShared;
    pTo->pShared = pShared;
    if (pShared)
        _InterlockedExchangeAdd(&pShared->nRefs, 1);
    pTo->nValue = pFrom->nValue;
    sub_000000014005CDA0((String_140035890*)pTo->aText, (const char*)((const void*)pFrom->aText[0]), pFrom->aText[1]);
    pTo->aFlags[0] = pFrom->aFlags[0];
    pTo->aFlags[1] = pFrom->aFlags[1];
    pTo->aFlags[2] = pFrom->aFlags[2];
    pTo->aFlags[3] = pFrom->aFlags[3];
    new (&pTo->tFirst) Member_1404D54C0(pFrom->tFirst);
    new (&pTo->tSecond) Member_1404D54C0(pFrom->tSecond);
    pTo->bLast = pFrom->bLast;
}

// Copies the callable into pWhere: the ids, a shared reference, the text, four flags, two members and a flag, then sets the final vtable.
// 0x0000000140C34390
Event140C34390* sub_0000000140C34390(const Event140C34390* pThis, Event140C34390* pWhere)
{
    pWhere->pVTable = g_0000000141717548;
    CopyBound_140C34390(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_000000014178E910;
    return pWhere;
}
