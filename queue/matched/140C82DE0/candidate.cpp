#include <new>

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned int nAlignment);
};

struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416AD660[];         // 0x00000001416AD660

void* sub_00000001405F75A0(void* pMemory, void* pArg1, void* pArg2);   // 0x00000001405F75A0
// iblis: differs the caller passes the constructor its two arguments, which its body may never read
void sub_00000001405F42B0(void* pBuffer, void* pSource, void* pExtra); // 0x00000001405F42B0

struct Style_140C82DE0
{
    void* pFirst;
    void* pSecond;

    Style_140C82DE0(const char* szName) : pFirst(nullptr), pSecond(nullptr) { sub_00000001405F42B0(this, (void*)szName, nullptr); }
};

struct Base_140C82DE0
{
    const void* pVtbl;                          // 0x00
    char aBase[0x88 - 0x08];                    // 0x08

    Base_140C82DE0(void* pArg1, void* pArg2) { sub_00000001405F75A0(this, pArg1, pArg2); }
};

// The panel's vtable goes in before its members are set.
struct Panel_140C82DE0 : Base_140C82DE0
{
    Panel_140C82DE0(void* pArg1, void* pArg2) : Base_140C82DE0(pArg1, pArg2) { pVtbl = g_00000001416AD660; }
};

struct Object_140C82DE0 : Panel_140C82DE0
{
    int n88 = 3;                                // 0x88
    float f8C = 0.5f;                           // 0x8C
    float f90 = 0.8f;                           // 0x90
    float f94 = 1.0f;                           // 0x94
    float f98 = 0.5f;                           // 0x98
    float f9C = 0.5f;                           // 0x9C
    float fA0 = 0.5f;                           // 0xA0
    Style_140C82DE0 tStyle = "PANEL/duroicon";   // 0xA8
    int nB8 = 0;                                // 0xB8
    int aBC[6] = {};                            // 0xBC
    int nD4 = 0;                                // 0xD4
    int nD8 = 0;                                // 0xD8

    Object_140C82DE0(void* pArg1, void* pArg2) : Panel_140C82DE0(pArg1, pArg2) {}
};

// Allocates and constructs the 0xe0-byte warning panel from the shared allocator. Returns null on failure.
// 0x0000000140C82DE0
Object_140C82DE0* sub_0000000140C82DE0(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Alloc(0xe0, 4);
    return pMemory ? new (pMemory) Object_140C82DE0(pArg1, pArg2) : nullptr;
}
