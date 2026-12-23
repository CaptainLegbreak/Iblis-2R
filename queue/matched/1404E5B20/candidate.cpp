struct Allocator_1404E5B20
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_00000001417376C8[];   // 0x00000001417376C8
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

// A string with a 16-byte inline buffer; the top bit of its capacity says the storage is its own buffer.
struct String_1404E5B20
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[16];                       // 0x18

    void Init()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
};

#pragma pack(push, 4)
struct Object_1404E5B20
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    int n168;                               // 0x168
    char unk0x16C[0x170 - 0x16C];
    void* p170;                             // 0x170
    void* p178;                             // 0x178
    int n180;                               // 0x180
    int n184;                               // 0x184
    int n188;                               // 0x188
    int n18C;                               // 0x18C
    int n190;                               // 0x190
    float f194;                             // 0x194
    float f198;                             // 0x198
    float f19C;                             // 0x19C
    float f1A0;                             // 0x1A0
    float f1A4;                             // 0x1A4
    float f1A8;                             // 0x1A8
    float f1AC;                             // 0x1AC
    float f1B0;                             // 0x1B0
    void* a1B4[4];                          // 0x1B4
    char unk0x1D4[0x1D8 - 0x1D4];
    String_1404E5B20 t1D8;                  // 0x1D8
    bool b200;                              // 0x200
    bool b201;                              // 0x201
    char unk0x202[0x208 - 0x202];
};
#pragma pack(pop)

inline Object_1404E5B20* Construct_1404E5B20(Object_1404E5B20* pThis, void* pFirst, void* pSecond)
{
    Object_14066E350(pThis, pFirst, pSecond);
    pThis->pVtbl = g_00000001417376C8;
    pThis->n168 = -1;
    pThis->p170 = 0;
    pThis->p178 = 0;
    pThis->n180 = -1;
    pThis->n184 = 255;
    pThis->n188 = 255;
    pThis->n18C = 255;
    pThis->n190 = 255;
    pThis->f194 = 1.0f;
    pThis->f198 = 1.0f;
    pThis->f19C = 1.0f;
    pThis->f1A0 = 1.0f;
    pThis->f1A4 = 0.75f;
    pThis->f1A8 = 0.75f;
    pThis->f1AC = 0.75f;
    pThis->f1B0 = 1.0f;
    memset(pThis->a1B4, 0, sizeof(pThis->a1B4));
    pThis->t1D8.Init();
    pThis->b200 = false;
    pThis->b201 = false;
    return pThis;
}

// Allocates the 0x208-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x00000001404E5B20
Object_1404E5B20* sub_00000001404E5B20(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_1404E5B20*>((char*)&g_0000000141A87F18)->Alloc(0x208, 4);
    return pMemory ? Construct_1404E5B20((Object_1404E5B20*)pMemory, pFirst, pSecond) : 0;
}
