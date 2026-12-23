#include <new>

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned int nAlignment);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_0000000141796450[];         // 0x0000000141796450

void* sub_0000000140666EE0(void* pMemory, void* pArg1, void* pArg2);   // 0x0000000140666EE0
// iblis: differs the caller passes the constructor its two arguments, which its body may never read
void sub_0000000140663BF0(void* pBuffer, void* pSource, void* pExtra); // 0x0000000140663BF0

struct Style_140CC5230
{
    void* pFirst;
    void* pSecond;

    Style_140CC5230(const char* szName) : pFirst(nullptr), pSecond(nullptr) { sub_0000000140663BF0(this, (void*)szName, nullptr); }
};

struct Base_140CC5230
{
    const void* pVtbl;                          // 0x00
    char aBase[0x88 - 0x08];                    // 0x08

    Base_140CC5230(void* pArg1, void* pArg2) { sub_0000000140666EE0(this, pArg1, pArg2); }
};

// The panel's vtable goes in before its members are set.
struct Panel_140CC5230 : Base_140CC5230
{
    Panel_140CC5230(void* pArg1, void* pArg2) : Base_140CC5230(pArg1, pArg2) { pVtbl = g_0000000141796450; }
};

struct Object_140CC5230 : Panel_140CC5230
{
    int n88 = 5;                                // 0x88
    int n8C = 50;                               // 0x8C
    int n90 = 25;                               // 0x90
    int n94 = 10;                               // 0x94
    int n98 = 15;                               // 0x98
    int n9C = 10;                               // 0x9C
    int nA0 = 5;                                // 0xA0
    int nA4 = 5;                                // 0xA4
    int nA8 = 4;                                // 0xA8
    int nAC = 2;                                // 0xAC
    int nB0 = 15;                               // 0xB0
    int nB4 = 10;                               // 0xB4
    int nB8 = 5;                                // 0xB8
    int nBC = 5;                                // 0xBC
    int nC0 = 4;                                // 0xC0
    int nC4 = 2;                                // 0xC4
    Style_140CC5230 tStyle = "PANEL/invwarn";   // 0xC8
    void* pD8 = nullptr;                        // 0xD8
    void* pE0 = nullptr;                        // 0xE0
    void* pE8 = nullptr;                        // 0xE8

    Object_140CC5230(void* pArg1, void* pArg2) : Panel_140CC5230(pArg1, pArg2) {}
};

// Allocates and constructs the 0xF0-byte warning panel from the shared allocator. Returns null on failure.
// 0x0000000140CC5230
Object_140CC5230* sub_0000000140CC5230(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Alloc(0xF0, 4);
    return pMemory ? new (pMemory) Object_140CC5230(pArg1, pArg2) : nullptr;
}
