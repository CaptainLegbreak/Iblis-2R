extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)

struct RefCount_1405912E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

inline bool IncrementIfNonZero_1405912E0(RefCount_1405912E0* pRep)
{
    long nCount = *(long*)&pRep->nUses;
    while (nCount != 0)
    {
        long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}

struct Obj_1405912E0
{
    char aData[0x128];                      // 0x00
    volatile char nState;                   // 0x128
};

struct Weak_1405912E0
{
    Obj_1405912E0* pObject;                 // 0x00
    RefCount_1405912E0* pRep;               // 0x08
};

// Keeps the reference alive; releases it on destruction.
struct Handle_1405912E0
{
    Obj_1405912E0* pObject;                 // 0x00
    RefCount_1405912E0* pRep;               // 0x08

    Handle_1405912E0(const Weak_1405912E0& tWeak)
    {
        pObject = tWeak.pObject;
        RefCount_1405912E0* p = tWeak.pRep;
        pRep = p;
        if (p && !IncrementIfNonZero_1405912E0(p))
            pObject = 0;
    }
    __forceinline ~Handle_1405912E0()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            RefCount_1405912E0* pCount = pRep;
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRep->DeleteThis();
        }
    }
};

// The same reference as the one the resource table passes on; it keeps no reference of its own.
struct Shared_1405912E0
{
    Obj_1405912E0* pObject;                 // 0x00
    RefCount_1405912E0* pRep;               // 0x08

    Shared_1405912E0(const Shared_1405912E0& o) : pObject(o.pObject), pRep(o.pRep) {}
    Shared_1405912E0(const Weak_1405912E0& tWeak)
    {
        pObject = tWeak.pObject;
        RefCount_1405912E0* p = tWeak.pRep;
        pRep = p;
        if (p && !IncrementIfNonZero_1405912E0(p))
            pObject = 0;
    }
};

struct Entry_1405912E0
{
    unsigned int nId;                       // 0x00
    int unk0x04;                            // 0x04
    char tData[8];                          // 0x08
};

struct EntryRef_1405912E0
{
    Entry_1405912E0* pEntry;
    EntryRef_1405912E0(const EntryRef_1405912E0& o) : pEntry(o.pEntry) {}
};

struct Item_1405912E0
{
    unsigned int n00;                       // 0x00
    int unk0x04;                            // 0x04
    void* pData;                            // 0x08
    unsigned long long nSize;               // 0x10
};

struct Record_1405912E0
{
    unsigned int nId;                       // 0x00
    char aPad[0xC8 - 0x04];                 // 0x04
    char aVector[0x18];                     // 0xC8
};

struct Resource_1405912E0
{
    volatile int nState;                    // 0x00
    const char* pData;                      // 0x08
    unsigned long long nSize;               // 0x10
};

struct Member_1405912E0
{
    ~Member_1405912E0();   // 0x000000014006A120
    char aData[0x38];
};

struct Object_1405912E0
{
    Object_1405912E0();   // 0x0000000140069180
    __forceinline ~Object_1405912E0() { Clear(); }
    void Clear();   // 0x0000000140069EC0

    char aHead[0x20];                       // 0x00
    Member_1405912E0 tMember;               // 0x20
};

struct Owner_1405912E0
{
    const char* pName;                      // 0x00
    char aPad[0x108 - 0x08];                // 0x08
    Weak_1405912E0 tWeak;                   // 0x108
    unsigned int nId;                       // 0x118
};

unsigned int sub_00000001400DD590(const char* szText, unsigned int nHash);   // 0x00000001400DD590
__declspec(noalias) EntryRef_1405912E0 sub_0000000140840450(unsigned int nHash);   // 0x0000000140840450
void* sub_00000001405A0E50(unsigned char nState, void* pKey);   // 0x00000001405A0E50
Item_1405912E0* sub_00000001405A19B0(void* pVector, const unsigned int& nKey);   // 0x00000001405A19B0
bool sub_00000001407C8A30(Object_1405912E0* pObject, void* p2, void* p3, void* p4);   // 0x00000001407C8A30
void sub_00000001406E4C00(void* pCtx, Object_1405912E0* pDocument, const char* pName);   // 0x00000001406E4C00
void sub_0000000140702140(void* pCtx, Object_1405912E0* pDocument);   // 0x0000000140702140
int sub_000000014057C680(void* pCtx);   // 0x000000014057C680
__declspec(noalias) void sub_000000014083FD00(unsigned int nId, Shared_1405912E0 tShared, void* pData);   // 0x000000014083FD00
void sub_0000000140840C20(int nHash);   // 0x0000000140840C20

static inline unsigned char ToLower_1405912E0(unsigned char c)
{
    return (unsigned char)((unsigned char)(c - 'A') <= 25 ? c + 32 : c);
}

__forceinline unsigned int HashText_1405912E0(const char* szText)
{
    return *szText ? sub_00000001400DD590(szText + 1, (0x811C9DC5 ^ ToLower_1405912E0(*szText)) * 0x1000193) : 0x811C9DC5;
}

// 0x00000001405912E0
void sub_00000001405912E0(Owner_1405912E0* pThis, const Weak_1405912E0* pWeak)
{
    const unsigned int nHash = HashText_1405912E0(pThis->pName);
    EntryRef_1405912E0 tRef = sub_0000000140840450(nHash);
    void* pData = tRef.pEntry->tData;
    if (tRef.pEntry)
    {
        const unsigned char bState = pThis->tWeak.pObject->nState;
        if (bState == 0)
        {
            Record_1405912E0* pRecord = (Record_1405912E0*)sub_00000001405A0E50(bState, tRef.pEntry);
            pRecord->nId = tRef.pEntry->nId;
            Item_1405912E0* pItem = sub_00000001405A19B0(pRecord->aVector, pThis->nId);
            pItem->n00 = pThis->nId;
            const Resource_1405912E0* pResource = (const Resource_1405912E0*)pWeak->pObject;
            void* pData2 = (char*)pResource->pData + (unsigned long long)pItem->pData;
            unsigned long long nSize = pItem->nSize;
            Handle_1405912E0 tShared(pThis->tWeak);
            Object_1405912E0 tDocument;
            if (sub_00000001407C8A30(&tDocument, pData2, (void*)nSize, (void*)pThis->pName))
                sub_00000001406E4C00(&tShared.pObject->aData[8], &tDocument, pThis->pName);
            else
                sub_000000014057C680(&tShared.pObject->aData[8]);
            _InterlockedExchange8(&tShared.pObject->nState, 1);
        }
        sub_000000014083FD00(pThis->nId, *pWeak, pData);
        sub_0000000140840C20(tRef.pEntry->nId);
    }
}
