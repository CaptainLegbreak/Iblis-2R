// Dynamic initializer of a reference-counted global string: a block from the default allocator holding the count,
// the length and capacity and a four-character text, released at exit.
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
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

sub_000000014002CC70_Allocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give
void sub_00000001415B4DA0();   // 0x00000001415B4DA0

struct RefString_1400363A0
{
    long nRefs;                          // 0x00
    char unk0x04[0x04];
    unsigned long long nLength;          // 0x08
    unsigned long long nCapacity;        // 0x10
    char aText[1];                       // 0x18
};

extern long* g_0000000141E16A08;   // 0x0000000141E16A08
extern const char g_0000000141739B38[];   // 0x0000000141739B38

inline RefString_1400363A0* String_1400363A0() { return reinterpret_cast<RefString_1400363A0*>(g_0000000141E16A08); }

// 0x00000001400363A0
void sub_00000001400363A0()
{
    sub_000000014002CC70_Allocator* pAllocator = sub_0000000140BB4BD0();
    sub_000000014002CC70_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    RefString_1400363A0* pString = (RefString_1400363A0*)pfnAlloc(pAllocator, 0x1D, 0x10);
    pString->nLength = 4;
    pString->nCapacity = 4;
    pString->nRefs = 1;
    g_0000000141E16A08 = &pString->nRefs;
    memcpy(String_1400363A0()->aText, g_0000000141739B38, 4);
    String_1400363A0()->aText[4] = 0;
    String_1400363A0()->nLength = 4;
    atexit(sub_00000001415B4DA0);
}
