extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <string.h>
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern void* g_00000001416DE220[];   // 0x00000001416DE220

// The lookup key: a small message (vtable 0x1416DE220) with three set fields.
struct Key_140BCB890
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    union { long long nBits; struct { int nHasBits; int n14; }; };   // 0x10
    int nValue;                             // 0x18
    char szTag[4];                          // 0x1C
    int nLimit;                             // 0x20

    Key_140BCB890()
    {
        nBits = 0;
        pVtbl = g_00000001416DE220;
        p08 = 0;
        nValue = 0;
        *(int*)szTag = 0;
        nLimit = 0;
    }
    ~Key_140BCB890()
    {
        pVtbl = g_00000001416DE220;
        sub_0000000140A02FE0(&p08);
    }
};

struct Entry_140BCB890
{
    char a00[0x48];
    int nValue;                             // 0x48
    char a4C[0x04];
    bool bEnabled;                          // 0x50
    char a51[0x3F];
    bool bValid;                            // 0x90
    char a91[0x07];
};

extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8

// The request: a message (vtable 0x1416DE3E8) with one set int and the lookup key inside it.
struct Request_140BCB890
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    int nHasBits;                           // 0x10
    long long n14;                          // 0x14
    char a1C[0x28 - 0x1C];
    Key_140BCB890 tKey;                     // 0x28

    Request_140BCB890()
    {
        pVtbl = g_00000001416DE3E8;
        p08 = 0;
        nHasBits = 0;
        n14 = 0;
    }
    ~Request_140BCB890()
    {
        pVtbl = g_00000001416DE3E8;
        sub_0000000140A02FE0(&p08);
    }
    void SetValue(int n)
    {
        nHasBits = 1;
        *(int*)((char*)this + 0x18) = n;
    }
};

struct Owner_140BCB890
{
    char a00000[0x1E188];
    Entry_140BCB890* pEntries;              // 0x1E188
};

struct Guard_140BC8ED0;
struct Lock_140BC8ED0;
bool sub_0000000140BC8ED0(Guard_140BC8ED0* pGuard, Lock_140BC8ED0* pLock);   // 0x0000000140BC8ED0
bool sub_0000000140BCFA70(Owner_140BCB890* pOwner, Key_140BCB890* pKey, long long* pIndex, void* pUnused, void* pContext);   // 0x0000000140BCFA70
bool sub_0000000140BCB690(Owner_140BCB890* pOwner, Request_140BCB890* pRequest, void* pContext);   // 0x0000000140BCB690

__forceinline void SetKey_140BCB890(Key_140BCB890& tKey, int nValue)
{
    tKey.nHasBits |= 7;
    tKey.nValue = nValue;
    tKey.nLimit = 100;
    memcpy(tKey.szTag, "ISO", 4);
}

// Sends the request for the "ISO" entry of an id when that entry is valid and enabled; returns what the send returns.
// 0x0000000140BCB890
bool sub_0000000140BCB890(Owner_140BCB890* pThis, const int* pId, void* pContext)
{
    int nId = *pId;
    bool bResult = false;
    Request_140BCB890 tRequest;
    SetKey_140BCB890(tRequest.tKey, nId);
    sub_0000000140BC8ED0(reinterpret_cast<Guard_140BC8ED0*>(pContext), reinterpret_cast<Lock_140BC8ED0*>(pThis));
    sub_0000000140BC8ED0(reinterpret_cast<Guard_140BC8ED0*>(pContext), reinterpret_cast<Lock_140BC8ED0*>(pThis));

    long long nIndex;
    bool bFound;
    {
        Key_140BCB890 tKey;
        SetKey_140BCB890(tKey, nId);
        bFound = sub_0000000140BCFA70(pThis, &tKey, &nIndex, nullptr, pContext);
    }
    if (bFound)
    {
        Entry_140BCB890* pEntry = &pThis->pEntries[nIndex];
        if (pEntry->bValid && pEntry->bEnabled)
        {
            tRequest.SetValue(pEntry->nValue);
            bResult = sub_0000000140BCB690(pThis, &tRequest, pContext);
        }
    }
    return bResult;
}
