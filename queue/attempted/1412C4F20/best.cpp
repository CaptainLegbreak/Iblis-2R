#include <intrin.h>
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Array_140064770;
void sub_0000000140064770(Array_140064770* pArray);   // 0x0000000140064770
struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120
struct Owner_0000000141298C60;
void sub_0000000141298C60(Owner_0000000141298C60* pThis);   // 0x0000000141298C60
struct Node_1412C6240;
void sub_00000001412C6240(void* pTree, Node_1412C6240* pNode);   // 0x00000001412C6240
struct Node_1412C62E0;
void sub_00000001412C62E0(void* pTree, Node_1412C62E0* pNode);   // 0x00000001412C62E0
extern const char g_000000014170CB98[];   // 0x000000014170CB98
extern const char g_000000014164B2C8[];   // 0x000000014164B2C8

struct Shared_1412C6240 { virtual void Slot0(); virtual void Slot1(); virtual void ReleaseValue(); virtual void ReleaseControl(); long nRefs, nWeak; };
struct RefCount_14091BF80 { virtual void Slot0(); virtual void Slot1(); virtual void Destroy(); virtual void DeleteThis(); long nUses; long nWeaks; };



// 0x00000001412C4F20
void sub_00000001412C4F20(char* pThis)
{
    *(const void**)pThis = g_000000014170CB98;
    _RTL_CRITICAL_SECTION* pLock = reinterpret_cast<_RTL_CRITICAL_SECTION*>(pThis + 0x88);
    EnterCriticalSection(pLock);
    pThis[0xE2] = 1;
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(pThis + 0x88));
    sub_0000000140064770(reinterpret_cast<Array_140064770*>(pThis + 0x150));
    if (*(long long*)(pThis + 0x140) >= 0) {
        void* pData = *(void**)(pThis + 0x130);
        sub_0000000140B3AC60()->Free(pData);
        *(void**)(pThis + 0x130) = nullptr;
    }
    sub_00000001412C6240(pThis + 0x108, *(Node_1412C6240**)(pThis + 0x108));
    Member_14006EFD0(reinterpret_cast<D2BucketTable*>(pThis + 0xE8));
    sub_00000001412C6240(pThis + 0xB8, *(Node_1412C6240**)(pThis + 0xB8));
    DeleteCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(pThis + 0x88));
    sub_0000000141298C60(reinterpret_cast<Owner_0000000141298C60*>(pThis + 0x78));
    sub_0000000141298C60(reinterpret_cast<Owner_0000000141298C60*>(pThis + 0x68));
    sub_0000000141298C60(reinterpret_cast<Owner_0000000141298C60*>(pThis + 0x58));
    Shared_1412C6240* pFirst = *(Shared_1412C6240**)(pThis + 0x50);
    if (pFirst && _InterlockedExchangeAdd(&pFirst->nRefs, -1) == 1) {
        pFirst->ReleaseValue();
        if (_InterlockedExchangeAdd(&pFirst->nWeak, -1) == 1)
            pFirst->ReleaseControl();
    }
    RefCount_14091BF80* pSecond = *(RefCount_14091BF80**)(pThis + 0x40);
    if (pSecond && _InterlockedExchangeAdd(&pSecond->nUses, -1) == 1) {
        pSecond->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pSecond->nWeaks, -1);
        nWeaks -= 1;
        if (!nWeaks)
            pSecond->DeleteThis();
    }
    sub_00000001412C62E0(pThis + 8, *(Node_1412C62E0**)(pThis + 8));
    *(const void**)pThis = g_000000014164B2C8;
}
