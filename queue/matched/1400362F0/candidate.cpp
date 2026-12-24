// Dynamic initializer of a reference-counted global string: a block from the default allocator holding the count,
// the length and capacity and a four-character text, released at exit.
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
void sub_0000000141526620();   // 0x0000000141526620

struct RefString_1400362F0
{
    long nRefs;                          // 0x00
    char unk0x04[0x04];
    unsigned long long nLength;          // 0x08
    unsigned long long nCapacity;        // 0x10
    char aText[1];                       // 0x18
};

extern long* g_0000000141D27788;   // 0x0000000141D27788
extern const char g_000000014164D0D0[];   // 0x000000014164D0D0

inline RefString_1400362F0* String_1400362F0() { return reinterpret_cast<RefString_1400362F0*>(g_0000000141D27788); }

// 0x00000001400362F0
void sub_00000001400362F0()
{
    sub_000000014002CC70_Allocator* pAllocator = sub_0000000140B3AC60();
    sub_000000014002CC70_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    RefString_1400362F0* pString = (RefString_1400362F0*)pfnAlloc(pAllocator, 0x1D, 0x10);
    pString->nLength = 4;
    pString->nCapacity = 4;
    pString->nRefs = 1;
    g_0000000141D27788 = &pString->nRefs;
    memcpy(String_1400362F0()->aText, g_000000014164D0D0, 4);
    String_1400362F0()->aText[4] = 0;
    String_1400362F0()->nLength = 4;
    atexit(sub_0000000141526620);
}
