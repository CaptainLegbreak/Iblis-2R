extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <string.h>
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

// The lookup key: a small message (vtable 0x1417CBF80) with three set fields.
struct Key_140C46CC0
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    union { long long nBits; struct { int nHasBits; int n14; }; };   // 0x10
    int nValue;                             // 0x18
    char szTag[4];                          // 0x1C
    int nLimit;                             // 0x20

    Key_140C46CC0()
    {
        nBits = 0;
        pVtbl = g_00000001417CBF80;
        p08 = 0;
        nValue = 0;
        *(int*)szTag = 0;
        nLimit = 0;
    }
    ~Key_140C46CC0()
    {
        pVtbl = g_00000001417CBF80;
        sub_0000000140A7CCF0(&p08);
    }
};

struct Entry_140C46CC0
{
    char a00[0x48];
    int nValue;                             // 0x48
    char a4C[0x04];
    bool bEnabled;                          // 0x50
    char a51[0x3F];
    bool bValid;                            // 0x90
    char a91[0x07];
};

extern void* g_00000001417CBD98[];   // 0x00000001417CBD98

// The request: a message (vtable 0x1417CBD98) with one set int and the lookup key inside it.
struct Request_140C46CC0
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    int nHasBits;                           // 0x10
    long long n14;                          // 0x14
    char a1C[0x28 - 0x1C];
    Key_140C46CC0 tKey;                     // 0x28

    Request_140C46CC0()
    {
        pVtbl = g_00000001417CBD98;
        p08 = 0;
        nHasBits = 0;
        n14 = 0;
    }
    ~Request_140C46CC0()
    {
        pVtbl = g_00000001417CBD98;
        sub_0000000140A7CCF0(&p08);
    }
    void SetValue(int n)
    {
        nHasBits = 1;
        *(int*)((char*)this + 0x18) = n;
    }
};

struct Owner_140C46CC0
{
    char a00000[0x1E188];
    Entry_140C46CC0* pEntries;              // 0x1E188
};

struct Guard_140C44300;
struct Lock_140C44300;
bool sub_0000000140C44300(Guard_140C44300* pGuard, Lock_140C44300* pLock);   // 0x0000000140C44300
bool sub_0000000140C4AEA0(Owner_140C46CC0* pOwner, Key_140C46CC0* pKey, long long* pIndex, void* pUnused, void* pContext);   // 0x0000000140C4AEA0
bool sub_0000000140C46AC0(Owner_140C46CC0* pOwner, Request_140C46CC0* pRequest, void* pContext);   // 0x0000000140C46AC0

__forceinline void SetKey_140C46CC0(Key_140C46CC0& tKey, int nValue)
{
    tKey.nHasBits |= 7;
    tKey.nValue = nValue;
    tKey.nLimit = 100;
    memcpy(tKey.szTag, "ISO", 4);
}

// Sends the request for the "ISO" entry of an id when that entry is valid and enabled; returns what the send returns.
// 0x0000000140C46CC0
bool sub_0000000140C46CC0(Owner_140C46CC0* pThis, const int* pId, void* pContext)
{
    int nId = *pId;
    bool bResult = false;
    Request_140C46CC0 tRequest;
    SetKey_140C46CC0(tRequest.tKey, nId);
    sub_0000000140C44300(reinterpret_cast<Guard_140C44300*>(pContext), reinterpret_cast<Lock_140C44300*>(pThis));
    sub_0000000140C44300(reinterpret_cast<Guard_140C44300*>(pContext), reinterpret_cast<Lock_140C44300*>(pThis));

    long long nIndex;
    bool bFound;
    {
        Key_140C46CC0 tKey;
        SetKey_140C46CC0(tKey, nId);
        bFound = sub_0000000140C4AEA0(pThis, &tKey, &nIndex, nullptr, pContext);
    }
    if (bFound)
    {
        Entry_140C46CC0* pEntry = &pThis->pEntries[nIndex];
        if (pEntry->bValid && pEntry->bEnabled)
        {
            tRequest.SetValue(pEntry->nValue);
            bResult = sub_0000000140C46AC0(pThis, &tRequest, pContext);
        }
    }
    return bResult;
}
