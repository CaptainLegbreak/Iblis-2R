// Dynamic initializer of a reference-counted global string: a block from the default allocator holding the count,
// the length and capacity and a 16-character text, released at exit.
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
void sub_00000001415B4E60();   // 0x00000001415B4E60

struct RefString_140036520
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
extern SharedBlock* g_0000000141E169C0;   // 0x0000000141E169C0
extern const char g_0000000141739CE8[];   // 0x0000000141739CE8

inline RefString_140036520* String_140036520() { return reinterpret_cast<RefString_140036520*>(g_0000000141E169C0); }

// 0x0000000140036520
void sub_0000000140036520()
{
    sub_000000014002CC70_Allocator* pAllocator = sub_0000000140BB4BD0();
    sub_000000014002CC70_AllocFn pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    RefString_140036520* pString = (RefString_140036520*)pfnAlloc(pAllocator, 0x29, 0x10);
    pString->nLength = 0x10;
    pString->nCapacity = 0x10;
    pString->nRefs = 1;
    g_0000000141E169C0 = reinterpret_cast<SharedBlock*>(&pString->nRefs);
    memcpy(String_140036520()->aText, g_0000000141739CE8, 0x10);
    String_140036520()->aText[0x10] = 0;
    String_140036520()->nLength = 0x10;
    atexit(sub_00000001415B4E60);
}
