// iblis: std:c++17
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

struct String_140035890
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct RefCount_1413AE8A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

struct Source_1413AE8A0
{
    char pad00[0x50];
    int nState;                             // 0x50
    char pad54[4];
    const char* pText;                      // 0x58
    unsigned long long nLength;             // 0x60
    char pad68[0x18];
    int nValue;                             // 0x80
    unsigned short wFlags;                  // 0x84
};

// What the getter returns: a kind, a name and two values.
struct Info_1413AE8A0
{
    int nKind;                              // 0x00
    String_140035890 tName;                 // 0x08
    int nValue;                             // 0x30
    unsigned short wFlags;                  // 0x34
};

struct Fallback_1413AE8A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual Info_1413AE8A0* Get(Info_1413AE8A0* pResult);
};

struct Getter_1413AE8A0
{
    char pad00[8];
    Fallback_1413AE8A0* pFallback;          // 0x08
    char pad10[8];
    Source_1413AE8A0* pSource;              // 0x18 (weak)
    RefCount_1413AE8A0* pRep;               // 0x20

    Info_1413AE8A0* sub_00000001413AE8A0(Info_1413AE8A0* pResult);
};

__forceinline void Release_1413AE8A0(RefCount_1413AE8A0* pRep)
{
    if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
    {
        pRep->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRep->DeleteThis();
    }
}

// Reads the info from the source while it is alive and in state 2; otherwise asks the fallback.
// 0x00000001413AE8A0
Info_1413AE8A0* Getter_1413AE8A0::sub_00000001413AE8A0(Info_1413AE8A0* pResult)
{
    RefCount_1413AE8A0* pLocked = pRep;
    if (pLocked)
    {
        long nCount;
        do
        {
            if (pLocked)
            {
                nCount = pLocked->nUses;
            }
            if (!nCount)
                goto fallback;
        } while (_InterlockedCompareExchange(&pLocked->nUses, nCount + 1, nCount) != nCount);
        Source_1413AE8A0* pFrom = pSource;
        {
            if (pFrom && pFrom->nState == 2)
            {
                pResult->nKind = 2;
                sub_000000014005CDA0(&pResult->tName, pFrom->pText, pFrom->nLength);
                pResult->nValue = pFrom->nValue;
                pResult->wFlags = pFrom->wFlags;
                Release_1413AE8A0(pLocked);
                return pResult;
            }
        }
        Release_1413AE8A0(pLocked);
    }
    fallback:
    pFallback->Get(pResult);
    return pResult;
}
