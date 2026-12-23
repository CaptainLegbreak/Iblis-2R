#include "D2R/Allocator.h"

typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);

struct Lock_141329650
{
    CRITICAL_SECTION tSection;
};

struct Holder_00000001413296D0
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
};

Lock_141329650* sub_0000000141329650();   // 0x0000000141329650
Holder_00000001413296D0* sub_00000001413296D0();   // 0x00000001413296D0

// Removes the entry from the shared list under its lock, searching from the back.
// iblis: inlined from 0x14132A4D0
__forceinline void sub_000000014132A4D0(void* pEntry)
{
    Lock_141329650* pLock = sub_0000000141329650();
    EnterCriticalSection(&pLock->tSection);
    Holder_00000001413296D0* pList = sub_00000001413296D0();
    if (pList->pData[pList->nCount - 1] != pEntry)
    {
        for (void** pIt = pList->pData + pList->nCount; pIt != pList->pData; --pIt)
        {
            if (pIt[-1] == pEntry)
            {
                // the image calls memcpy here although the ranges overlap; its memcpy copies overlapping ranges safely
                memcpy(pIt - 1, pIt, (pList->pData + pList->nCount - pIt) * sizeof(void*));
                --pList->nCount;
                break;
            }
        }
    }
    else
    {
        --pList->nCount;
    }
    LeaveCriticalSection(&pLock->tSection);
}

struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30
struct Table_14084BAD0;
void sub_000000014084BAD0(Table_14084BAD0* pThis);   // 0x000000014084BAD0

struct MemberA_14132A0A0
{
    char data[0x20];

    __forceinline ~MemberA_14132A0A0() { sub_000000014084BAD0((Table_14084BAD0*)this); }
};
struct MemberB_14132A0A0
{
    char data[0x20];

    __forceinline ~MemberB_14132A0A0() { Member_140079D20((D2BucketTable*)this); }
};

struct Base_14132A0A0
{
    virtual void Vf0() = 0;
    virtual void Vf1() = 0;
    virtual void Vf2() = 0;
    virtual void Vf3() = 0;
    virtual void Vf4() = 0;
    virtual ~Base_14132A0A0() {}
};
struct Object_14132A0A0 : Base_14132A0A0
{
    char unk0x008[0x10];
    MemberA_14132A0A0 t018;                 // 0x18
    MemberB_14132A0A0 t038;                 // 0x38

    Object_14132A0A0();
    void Vf0() override;   // 0x000000014132A1B0
    void Vf1() override;   // 0x000000014132A1F0
    void Vf2() override;   // 0x000000014132A2D0
    void Vf3() override;   // 0x000000014132A370
    void Vf4() override;   // 0x000000014132A4D0
    ~Object_14132A0A0() override { sub_000000014132A4D0(this); }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_14132A0A0::Object_14132A0A0() {}

// 0x000000014132A0A0 thunk vdtor:Object_14132A0A0
