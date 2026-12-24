extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Member_140488DA0
{
    void* aData[0x58 / 8];

    Member_140488DA0(const Member_140488DA0& other);   // 0x0000000140488DA0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A1420[];   // 0x00000001416A1420

struct Shared_140BB9380
{
    char unk0x00[0x0C];
    volatile long nRefs;                    // 0x0C
};

struct Bound_140BB9380
{
    unsigned long long nId;                 // 0x00
    Shared_140BB9380* pShared;              // 0x08
    unsigned long long nValue;              // 0x10
    unsigned long long aText[5];            // 0x18
    bool aFlags[4];                         // 0x40
    Member_140488DA0 tFirst;                // 0x48
    Member_140488DA0 tSecond;               // 0xA0
    bool bLast;                             // 0xF8
};
struct Event140BB9380
{
    void** pVTable;                         // 0x00
    Bound_140BB9380 tBound;                 // 0x08
};

__forceinline void CopyBound_140BB9380(Bound_140BB9380* pTo, const Bound_140BB9380* pFrom)
{
    pTo->nId = pFrom->nId;
    Shared_140BB9380* pShared = pFrom->pShared;
    pTo->pShared = pShared;
    if (pShared)
        _InterlockedExchangeAdd(&pShared->nRefs, 1);
    pTo->nValue = pFrom->nValue;
    sub_000000014005CDB0((String_1400357E0*)pTo->aText, (const char*)((const void*)pFrom->aText[0]), pFrom->aText[1]);
    pTo->aFlags[0] = pFrom->aFlags[0];
    pTo->aFlags[1] = pFrom->aFlags[1];
    pTo->aFlags[2] = pFrom->aFlags[2];
    pTo->aFlags[3] = pFrom->aFlags[3];
    new (&pTo->tFirst) Member_140488DA0(pFrom->tFirst);
    new (&pTo->tSecond) Member_140488DA0(pFrom->tSecond);
    pTo->bLast = pFrom->bLast;
}

// Copies the callable into pWhere: the ids, a shared reference, the text, four flags, two members and a flag, then sets the final vtable.
// 0x0000000140BB9380
Event140BB9380* sub_0000000140BB9380(const Event140BB9380* pThis, Event140BB9380* pWhere)
{
    pWhere->pVTable = g_000000014162B7F8;
    CopyBound_140BB9380(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_00000001416A1420;
    return pWhere;
}
