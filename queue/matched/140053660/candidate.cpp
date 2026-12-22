// A global's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): the compiler's
// vector constructor iterator, inlined, constructs each of the 5120 64-byte elements with sub_00000001400B0F20, the
// state block after the array is cleared, then the array's destructor sub_00000001415D4530 is registered with atexit.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
struct sub_00000001400B0F20_Value;
sub_00000001400B0F20_Value* sub_00000001400B0F20(sub_00000001400B0F20_Value* pObject);   // 0x00000001400B0F20
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D4530();   // 0x00000001415D4530
extern char g_0000000141E5ADB0[327680];   // 0x0000000141E5ADB0

struct State_140053660
{
    void* apSlots[8];               // 0x00
    void* pCurrent;                 // 0x40
    bool bActive;                   // 0x48
};

struct Node_140C9EBB0;
extern Node_140C9EBB0* g_0000000141EAADB0;   // 0x0000000141EAADB0

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

// 0x0000000140053660
void sub_0000000140053660()
{
    char* p = g_0000000141E5ADB0; unsigned long long n = 5120;
    while (n-- > 0) { sub_00000001400B0F20((sub_00000001400B0F20_Value*)p); p += 64; }
    (*(State_140053660*)&g_0000000141EAADB0).pCurrent = nullptr;
    memset((*(State_140053660*)&g_0000000141EAADB0).apSlots, 0, sizeof((*(State_140053660*)&g_0000000141EAADB0).apSlots));
    (*(State_140053660*)&g_0000000141EAADB0).bActive = false;
    atexit(sub_00000001415D4530);
}
