// Fills the difficulty-name list ("normal", "nightmare", "hell") and registers its destructor to run at exit. It
// stands for the compiler's dynamic initializer of the list.
#include <new>
extern "C" int atexit(void (*pfnExit)());

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
struct View_140493180;
String_1400357E0* sub_0000000140493180(String_1400357E0* pString, const View_140493180* pView);   // 0x0000000140493180
void sub_000000014005FB00(void* pEntry);   // 0x000000014005FB00

// A string with a 0x7C-character buffer of its own; the capacity's top bit marks that buffer.
struct String_140B88C00
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x7D];             // 0x18

    String_140B88C00(const char* pText);   // 0x0000000140B88C00
    __forceinline String_140B88C00(const String_140B88C00& tOther)
    {
        sub_0000000140493180((String_1400357E0*)this, (const View_140493180*)&tOther);
    }
    __forceinline ~String_140B88C00() { sub_000000014005FB00(this); }
};

inline String_140B88C00* UninitializedCopy_140046A60(const String_140B88C00* pFirst, const String_140B88C00* pLast, String_140B88C00* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) String_140B88C00(*pFirst);
    return pDest;
}

struct Vector_140046A60
{
    String_140B88C00* pData;        // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
};
extern Vector_140046A60 g_0000000141D64790;   // 0x0000000141D64790
void sub_00000001415309C0();   // 0x00000001415309C0

// 0x0000000140046A60
void sub_0000000140046A60()
{
    {
        const String_140B88C00 aNames[3] = { "normal", "nightmare", "hell" };
        g_0000000141D64790.pData = nullptr;
        g_0000000141D64790.nSize = 0;
        g_0000000141D64790.nCapacity = 0;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        auto pfnAllocate = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
        String_140B88C00* pData = (String_140B88C00*)pfnAllocate(pAllocator, 3 * sizeof(String_140B88C00), 16);
        g_0000000141D64790.pData = pData;
        g_0000000141D64790.nCapacity = 3;
        UninitializedCopy_140046A60(aNames, aNames + 3, pData);
        g_0000000141D64790.nSize = 3;
    }
    atexit(sub_00000001415309C0);
}
