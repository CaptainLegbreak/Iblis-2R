// Allocates and builds the 0x118-byte object: the base built by sub_140657920, then its own vtable and defaults
// (-0.5 and -23.0, a set flag, everything else zero). Null when the allocation fails.
struct sub_00000001406B1F40_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Object_140657920;
Object_140657920* sub_0000000140657920(Object_140657920* pThis, void* pFirst, void* pSecond);   // 0x0000000140657920

extern const char g_0000000141799B00[];   // 0x0000000141799B00

struct Object_140CF9430
{
    const void* pVtbl;                      // 0x000
    char aBase[0xC8];                       // 0x008
    float f0D0;                             // 0x0D0
    float f0D4;                             // 0x0D4
    unsigned long long n0D8;                // 0x0D8
    unsigned long long n0E0;                // 0x0E0
    unsigned long long n0E8;                // 0x0E8
    bool b0F0;                              // 0x0F0
    char aPad0F1[7];
    unsigned long long n0F8;                // 0x0F8
    unsigned long long n100;                // 0x100
    int n108;                               // 0x108
    bool b10C;                              // 0x10C
    char aPad10D[3];
    unsigned long long n110;                // 0x110
};

// 0x0000000140CF9430
Object_140CF9430* sub_0000000140CF9430(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<sub_00000001406B1F40_Heap*>((char*)&g_0000000141A87F18)->Alloc(0x118, 4);
    if (pMemory)
    {
        Object_140CF9430* pObject = (Object_140CF9430*)pMemory;
        sub_0000000140657920((Object_140657920*)pMemory, pFirst, pSecond);
        pObject->pVtbl = g_0000000141799B00;
        pObject->f0D0 = -0.5f;
        pObject->f0D4 = -23.0f;
        pObject->n0D8 = 0;
        pObject->n0E0 = 0;
        pObject->n0E8 = 0;
        pObject->b0F0 = true;
        pObject->n0F8 = 0;
        pObject->n100 = 0;
        pObject->n108 = 0;
        pObject->b10C = false;
        pObject->n110 = 0;
        return pObject;
    }
    return nullptr;
}
