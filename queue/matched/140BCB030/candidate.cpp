extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <string.h>
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern void* g_00000001416DE220[];   // 0x00000001416DE220

// The lookup key: a small message (vtable 0x1416DE220) with three set fields.
struct Key_140BCB030
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    union { long long nBits; struct { int nHasBits; int n14; }; };   // 0x10
    int nValue;                             // 0x18
    char szTag[4];                          // 0x1C
    int nLimit;                             // 0x20

    Key_140BCB030()
    {
        nBits = 0;
        pVtbl = g_00000001416DE220;
        p08 = 0;
        nValue = 0;
        *(int*)szTag = 0;
        nLimit = 0;
    }
    ~Key_140BCB030()
    {
        pVtbl = g_00000001416DE220;
        sub_0000000140A02FE0(&p08);
    }
};

struct Entry_140BCB030
{
    char a00[0x48];
    int nValue;                             // 0x48
    char a4C[0x04];
    bool bEnabled;                          // 0x50
    char a51[0x3F];
    bool bValid;                            // 0x90
    char a91[0x07];
};

struct Info_140BCB030
{
    char a00[0x18];
    int nValue;                             // 0x18
};

struct Result_140BCB030
{
    char a00[0x10];
    unsigned int nFlags;                    // 0x10
    char a14[0x04];
    int nValue;                             // 0x18

    void SetValue(int n)
    {
        nFlags |= 1;
        nValue = n;
    }
};

struct Owner_140BCB030
{
    char a00000[0x1E188];
    Entry_140BCB030* pEntries;              // 0x1E188
};

struct Guard_140BC8ED0;
struct Lock_140BC8ED0;
bool sub_0000000140BC8ED0(Guard_140BC8ED0* pGuard, Lock_140BC8ED0* pLock);   // 0x0000000140BC8ED0
bool sub_0000000140BCFA70(Owner_140BCB030* pOwner, Key_140BCB030* pKey, long long* pIndex, void* pUnused, void* pContext);   // 0x0000000140BCFA70

// Looks up the "ISO" entry for the info's value; when it is valid and enabled, copies its value into the result.
// 0x0000000140BCB030
bool sub_0000000140BCB030(Owner_140BCB030* pThis, Info_140BCB030* pInfo, Result_140BCB030* pResult, void* pContext)
{
    sub_0000000140BC8ED0(reinterpret_cast<Guard_140BC8ED0*>(pContext), reinterpret_cast<Lock_140BC8ED0*>(pThis));

    long long nIndex;
    bool bFound;
    {
        Key_140BCB030 tKey;
        tKey.nHasBits |= 7;
        tKey.nValue = pInfo->nValue;
        tKey.nLimit = 100;
        memcpy(tKey.szTag, "ISO", 4);
        bFound = sub_0000000140BCFA70(pThis, &tKey, &nIndex, nullptr, pContext);
    }
    if (bFound)
    {
        Entry_140BCB030* pEntry = &pThis->pEntries[nIndex];
        if (pEntry->bValid && pEntry->bEnabled)
        {
            pResult->SetValue(pEntry->nValue);
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    if (pEntry->bEnabled) { _ReadWriteBarrier(); }

            return true;
        }
    }
    return false;
}
