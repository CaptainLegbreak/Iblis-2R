// iblis: std:c++17
// 0x0000000140087A40: frees a light/visibility source made by 0x140087830: unlinks it from the global list (it must
// be in it), returns its type-2 extra record to that pool, then the source itself to its pool.
#include "D2Assert.h"
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140B4D810_Object;
void sub_0000000140B4DDE0(sub_0000000140B4D810_Object* pPool, void* pItem);   // 0x0000000140B4DDE0
// iblis: differs the same function, seen through the types this unit names

struct Light_140087830
{
    char pad00[0x28];
    Light_140087830* pNext;                 // 0x28
    int n30;                                // 0x30
    void* pExtra;                           // 0x38
};

extern _RTL_SRWLOCK g_0000000141D22818;   // 0x0000000141D22818
extern sub_0000000140B4D810_Object g_0000000141D22780;   // 0x0000000141D22780
extern _RTL_SRWLOCK g_0000000141D228B8;   // 0x0000000141D228B8
extern sub_0000000140B4D810_Object g_0000000141D22820;   // 0x0000000141D22820
static Light_140087830* g_0000000141DD23D0;   // 0x0000000141DD23D0
extern int g_0000000141DD23DC;   // 0x0000000141DD23DC

static __forceinline Light_140087830* FindLight(Light_140087830* pLight, Light_140087830** ppPrev)
{
    Light_140087830* pPrev = nullptr;
    for (Light_140087830* pCur = g_0000000141DD23D0; pCur; pCur = pCur->pNext)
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

// 0x0000000140087A40
void sub_0000000140087A40(Light_140087830* pLight)
{
    if (!pLight)
        return;
    Light_140087830* pPrev = nullptr;
    Light_140087830* pCur = FindLight(pLight, &pPrev);
    D2_ASSERT(pCur);
    if (pPrev)
        pPrev->pNext = pCur->pNext;
    else
        g_0000000141DD23D0 = pCur->pNext;
    void* pExtra = pLight->pExtra;
    if (pExtra)
    {
        AcquireSRWLockExclusive(&g_0000000141D228B8);
        sub_0000000140B4DDE0(&g_0000000141D22820, pExtra);
        ReleaseSRWLockExclusive(&g_0000000141D228B8);
    }
    AcquireSRWLockExclusive(&g_0000000141D22818);
    sub_0000000140B4DDE0(&g_0000000141D22780, pLight);
    ReleaseSRWLockExclusive(&g_0000000141D22818);
    ++g_0000000141DD23DC;
}
