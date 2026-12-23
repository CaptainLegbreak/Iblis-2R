// iblis: std:c++17
// 0x0000000140098090: frees a light/visibility source made by 0x140097E80: unlinks it from the global list (it must
// be in it), returns its type-2 extra record to that pool, then the source itself to its pool.
#include "D2Assert.h"
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140BC7BB0_Object;
void sub_0000000140BC8180(sub_0000000140BC7BB0_Object* pPool, void* pItem);   // 0x0000000140BC8180
// iblis: differs the same function, seen through the types this unit names

struct Light_140097E80
{
    char pad00[0x28];
    Light_140097E80* pNext;                 // 0x28
    int n30;                                // 0x30
    void* pExtra;                           // 0x38
};

extern _RTL_SRWLOCK g_0000000141E11A58;   // 0x0000000141E11A58
extern sub_0000000140BC7BB0_Object g_0000000141E119C0;   // 0x0000000141E119C0
// iblis: differs the same global, seen through the types this unit names
extern _RTL_SRWLOCK g_0000000141E11AF8;   // 0x0000000141E11AF8
extern sub_0000000140BC7BB0_Object g_0000000141E11A60;   // 0x0000000141E11A60
// iblis: differs the same global, seen through the types this unit names
static Light_140097E80* g_0000000141EC16A8;   // 0x0000000141EC16A8
extern int g_0000000141EC5EB4;   // 0x0000000141EC5EB4

static __forceinline Light_140097E80* FindLight(Light_140097E80* pLight, Light_140097E80** ppPrev)
{
    Light_140097E80* pPrev = nullptr;
    for (Light_140097E80* pCur = g_0000000141EC16A8; pCur; pCur = pCur->pNext)
    {
        if (pCur == pLight)
        {
            *ppPrev = pPrev;
            return pCur;
        }
        pPrev = pCur;
    }
    return nullptr;
}

// 0x0000000140098090
void sub_0000000140098090(Light_140097E80* pLight)
{
    if (!pLight)
        return;
    Light_140097E80* pPrev = nullptr;
    Light_140097E80* pCur = FindLight(pLight, &pPrev);
    D2_ASSERT(pCur);
    if (pPrev)
        pPrev->pNext = pCur->pNext;
    else
        g_0000000141EC16A8 = pCur->pNext;
    void* pExtra = pLight->pExtra;
    if (pExtra)
    {
        AcquireSRWLockExclusive(&g_0000000141E11AF8);
        sub_0000000140BC8180(&g_0000000141E11A60, pExtra);
        ReleaseSRWLockExclusive(&g_0000000141E11AF8);
    }
    AcquireSRWLockExclusive(&g_0000000141E11A58);
    sub_0000000140BC8180(&g_0000000141E119C0, pLight);
    ReleaseSRWLockExclusive(&g_0000000141E11A58);
    ++g_0000000141EC5EB4;
}
