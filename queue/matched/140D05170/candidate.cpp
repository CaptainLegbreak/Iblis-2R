#include <new>

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned int nAlignment);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_000000014179ABC0[];         // 0x000000014179ABC0

void* sub_0000000140666EE0(void* pMemory, void* pArg1, void* pArg2);   // 0x0000000140666EE0
// iblis: differs the caller passes the constructor its two arguments, which its body may never read
void sub_0000000140663BF0(void* pBuffer, void* pSource, void* pExtra); // 0x0000000140663BF0

struct Style_140D05170
{
    void* pFirst;
    void* pSecond;

    Style_140D05170(const char* szName) : pFirst(nullptr), pSecond(nullptr) { sub_0000000140663BF0(this, (void*)szName, nullptr); }
};

struct Base_140D05170
{
    const void* pVtbl;                          // 0x00
    char aBase[0x88 - 0x08];                    // 0x08

    Base_140D05170(void* pArg1, void* pArg2) { sub_0000000140666EE0(this, pArg1, pArg2); }
};

// The panel's vtable goes in before its members are set.
struct Panel_140D05170 : Base_140D05170
{
    Panel_140D05170(void* pArg1, void* pArg2) : Base_140D05170(pArg1, pArg2) { pVtbl = g_000000014179ABC0; }
};

struct Object_140D05170 : Panel_140D05170
{
    int n88 = 3;                                // 0x88
    float f8C = 0.5f;                           // 0x8C
    float f90 = 0.8f;                           // 0x90
    float f94 = 1.0f;                           // 0x94
    float f98 = 0.5f;                           // 0x98
    float f9C = 0.5f;                           // 0x9C
    float fA0 = 0.5f;                           // 0xA0
    Style_140D05170 tStyle = "PANEL/duroicon";   // 0xA8
    int nB8 = 0;                                // 0xB8
    int aBC[6] = {};                            // 0xBC
    int nD4 = 0;                                // 0xD4
    int nD8 = 0;                                // 0xD8

    Object_140D05170(void* pArg1, void* pArg2) : Panel_140D05170(pArg1, pArg2) {}
};

// Allocates and constructs the 0xe0-byte warning panel from the shared allocator. Returns null on failure.
// 0x0000000140D05170
Object_140D05170* sub_0000000140D05170(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Alloc(0xe0, 4);
    return pMemory ? new (pMemory) Object_140D05170(pArg1, pArg2) : nullptr;
}
