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

struct Lock_1412A3080
{
    CRITICAL_SECTION tSection;
};

struct Holder_00000001412A3100
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
};

Lock_1412A3080* sub_00000001412A3080();   // 0x00000001412A3080
Holder_00000001412A3100* sub_00000001412A3100();   // 0x00000001412A3100

// Removes the entry from the shared list under its lock, searching from the back.
// iblis: inlined from 0x1412A3F20
__forceinline void sub_00000001412A3F20(void* pEntry)
{
    Lock_1412A3080* pLock = sub_00000001412A3080();
    EnterCriticalSection(&pLock->tSection);
    Holder_00000001412A3100* pList = sub_00000001412A3100();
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
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120
struct Table_1407DA990;
void sub_00000001407DA990(Table_1407DA990* pThis);   // 0x00000001407DA990

struct MemberA_1412A3AF0
{
    char data[0x20];

    __forceinline ~MemberA_1412A3AF0() { sub_00000001407DA990((Table_1407DA990*)this); }
};
struct MemberB_1412A3AF0
{
    char data[0x20];

    __forceinline ~MemberB_1412A3AF0() { Member_14006EFD0((D2BucketTable*)this); }
};

struct Base_1412A3AF0
{
    virtual void Vf0() = 0;
    virtual void Vf1() = 0;
    virtual void Vf2() = 0;
    virtual void Vf3() = 0;
    virtual void Vf4() = 0;
    virtual ~Base_1412A3AF0() {}
};
struct Object_1412A3AF0 : Base_1412A3AF0
{
    char unk0x008[0x10];
    MemberA_1412A3AF0 t018;                 // 0x18
    MemberB_1412A3AF0 t038;                 // 0x38

    Object_1412A3AF0();
    void Vf0() override;   // 0x00000001412A3C00
    void Vf1() override;   // 0x00000001412A3C40
    void Vf2() override;   // 0x00000001412A3D20
    void Vf3() override;   // 0x00000001412A3DC0
    void Vf4() override;   // 0x00000001412A3F20
    ~Object_1412A3AF0() override { sub_00000001412A3F20(this); }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1412A3AF0::Object_1412A3AF0() {}

// 0x00000001412A3AF0 thunk vdtor:Object_1412A3AF0
