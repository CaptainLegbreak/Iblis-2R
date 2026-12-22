// Fills the difficulty-name list ("normal", "nightmare", "hell") and registers its destructor to run at exit. It
// stands for the compiler's dynamic initializer of the list.
#include <new>
extern "C" int atexit(void (*pfnExit)());

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
struct View_1404DF960;
String_140035890* sub_00000001404DF960(String_140035890* pString, const View_1404DF960* pView);   // 0x00000001404DF960
void sub_0000000140064A00(void* pEntry);   // 0x0000000140064A00

// A string with a 0x7C-character buffer of its own; the capacity's top bit marks that buffer.
struct String_140C03680
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x7D];             // 0x18

    String_140C03680(const char* pText);   // 0x0000000140C03680
    __forceinline String_140C03680(const String_140C03680& tOther)
    {
        sub_00000001404DF960((String_140035890*)this, (const View_1404DF960*)&tOther);
    }
    __forceinline ~String_140C03680() { sub_0000000140064A00(this); }
};

inline String_140C03680* UninitializedCopy_140046B10(const String_140C03680* pFirst, const String_140C03680* pLast, String_140C03680* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) String_140C03680(*pFirst);
    return pDest;
}

struct Vector_140046B10
{
    String_140C03680* pData;        // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
};
extern Vector_140046B10 g_0000000141E53B38;   // 0x0000000141E53B38
void sub_00000001415BF160();   // 0x00000001415BF160

// 0x0000000140046B10
void sub_0000000140046B10()
{
    {
        const String_140C03680 aNames[3] = { "normal", "nightmare", "hell" };
        g_0000000141E53B38.pData = nullptr;
        g_0000000141E53B38.nSize = 0;
        g_0000000141E53B38.nCapacity = 0;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        auto pfnAllocate = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
        String_140C03680* pData = (String_140C03680*)pfnAllocate(pAllocator, 3 * sizeof(String_140C03680), 16);
        g_0000000141E53B38.pData = pData;
        g_0000000141E53B38.nCapacity = 3;
        UninitializedCopy_140046B10(aNames, aNames + 3, pData);
        g_0000000141E53B38.nSize = 3;
    }
    atexit(sub_00000001415BF160);
}
