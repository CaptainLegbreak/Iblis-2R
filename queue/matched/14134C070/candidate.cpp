#include <intrin.h>
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Array_140069CC0;
void sub_0000000140069CC0(Array_140069CC0* pArray);   // 0x0000000140069CC0
struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30
struct Owner_000000014131F210;
void sub_000000014131F210(Owner_000000014131F210* pThis);   // 0x000000014131F210
struct Node_14134D7B0;
void sub_000000014134D7B0(void* pTree, Node_14134D7B0* pNode);   // 0x000000014134D7B0
struct Node_14134D850;
void sub_000000014134D850(void* pTree, Node_14134D850* pNode);   // 0x000000014134D850
extern const char g_00000001417FA178[];   // 0x00000001417FA178
extern const char g_0000000141737DD0[];   // 0x0000000141737DD0

struct Shared_14134D7B0 { virtual void Slot0(); virtual void Slot1(); virtual void ReleaseValue(); virtual void ReleaseControl(); long nRefs, nWeak; };
struct RefCount_14098EB40 { virtual void Slot0(); virtual void Slot1(); virtual void Destroy(); virtual void DeleteThis(); long nUses; long nWeaks; };



// 0x000000014134C070
void sub_000000014134C070(char* pThis)
{
    *(const void**)pThis = g_00000001417FA178;
    _RTL_CRITICAL_SECTION* pLock = reinterpret_cast<_RTL_CRITICAL_SECTION*>(pThis + 0x88);
    EnterCriticalSection(pLock);
    pThis[0xE2] = 1;
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(pThis + 0x88));
    sub_0000000140069CC0(reinterpret_cast<Array_140069CC0*>(pThis + 0x150));
    if (*(long long*)(pThis + 0x140) >= 0) {
        void* pData = *(void**)(pThis + 0x130);
        sub_0000000140BB4BD0()->Free(pData);
        *(void**)(pThis + 0x130) = nullptr;
    }
    sub_000000014134D7B0(pThis + 0x108, *(Node_14134D7B0**)(pThis + 0x108));
    Member_140079D20(reinterpret_cast<D2BucketTable*>(pThis + 0xE8));
    sub_000000014134D7B0(pThis + 0xB8, *(Node_14134D7B0**)(pThis + 0xB8));
    DeleteCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(pThis + 0x88));
    sub_000000014131F210(reinterpret_cast<Owner_000000014131F210*>(pThis + 0x78));
    sub_000000014131F210(reinterpret_cast<Owner_000000014131F210*>(pThis + 0x68));
    sub_000000014131F210(reinterpret_cast<Owner_000000014131F210*>(pThis + 0x58));
    Shared_14134D7B0* pFirst = *(Shared_14134D7B0**)(pThis + 0x50);
    if (pFirst && _InterlockedExchangeAdd(&pFirst->nRefs, -1) == 1) {
        pFirst->ReleaseValue();
        if (_InterlockedExchangeAdd(&pFirst->nWeak, -1) == 1)
            pFirst->ReleaseControl();
    }
    RefCount_14098EB40* pSecond = *(RefCount_14098EB40**)(pThis + 0x40);
    if (pSecond && _InterlockedExchangeAdd(&pSecond->nUses, -1) == 1) {
        pSecond->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pSecond->nWeaks, -1);
        nWeaks -= 1;
        if (!nWeaks)
            pSecond->DeleteThis();
    }
    sub_000000014134D850(pThis + 8, *(Node_14134D850**)(pThis + 8));
    *(const void**)pThis = g_0000000141737DD0;
}
