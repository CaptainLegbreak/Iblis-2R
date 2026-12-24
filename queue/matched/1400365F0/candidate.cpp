// Dynamic initializer of a reference-counted global string: a block from the default allocator holding the count,
// the length and capacity and a 16-character text, released at exit.
#include <cstring>

extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct sub_000000014002CC70_Allocator;
typedef void* (*sub_000000014002CC70_AllocFn)(sub_000000014002CC70_Allocator* pThis, unsigned long long nSize, unsigned long long nAlign);
struct sub_000000014002CC70_AllocatorVtbl
{
    void* pfnSlot0;
    sub_000000014002CC70_AllocFn pfnAlloc;   // 0x08
};
struct sub_000000014002CC70_Allocator
{
    sub_000000014002CC70_AllocatorVtbl* pVtbl;
};

sub_000000014002CC70_Allocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_00000001415267A0();   // 0x00000001415267A0

struct RefString_1400365F0
{
    long nRefs;                          // 0x00
    char unk0x04[0x04];
    unsigned long long nLength;          // 0x08
    unsigned long long nCapacity;        // 0x10
    char aText[1];                       // 0x18
};

struct SharedBlock
{
    long nRefCount;
};
extern SharedBlock* g_0000000141D27778;   // 0x0000000141D27778

inline RefString_1400365F0* String_1400365F0() { return reinterpret_cast<RefString_1400365F0*>(g_0000000141D27778); }

// 0x00000001400365F0
void sub_00000001400365F0()
{
    sub_000000014002CC70_Allocator* pAllocator = sub_0000000140B3AC60();
    sub_000000014002CC70_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    RefString_1400365F0* pString = (RefString_1400365F0*)pfnAlloc(pAllocator, 0x29, 0x10);
    pString->nLength = 0x10;
    pString->nCapacity = 0x10;
    pString->nRefs = 1;
    g_0000000141D27778 = reinterpret_cast<SharedBlock*>(&pString->nRefs);
    memcpy(String_1400365F0()->aText, "MissileSpawnType", 0x10);
    String_1400365F0()->aText[0x10] = 0;
    String_1400365F0()->nLength = 0x10;
    atexit(sub_00000001415267A0);
}
