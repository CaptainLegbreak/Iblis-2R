struct Allocator_140CD61E0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_0000000141797D88[];   // 0x0000000141797D88
void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

// A string with a 16-byte inline buffer; the top bit of its capacity says the storage is its own buffer.
struct String_140CD61E0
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
struct Object_140CD61E0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    int n168;                               // 0x168
    int n16C;                               // 0x16C
    int n170;                               // 0x170
    int n174;                               // 0x174
    int n178;                               // 0x178
    int n17C;                               // 0x17C
    int n180;                               // 0x180
    int n184;                               // 0x184
    int n188;                               // 0x188
    int n18C;                               // 0x18C
    int n190;                               // 0x190
    int n194;                               // 0x194
    String_140CD61E0 t198;                  // 0x198
    String_140CD61E0 t1C0;                  // 0x1C0
    String_140CD61E0 t1E8;                  // 0x1E8
    String_140CD61E0 t210;                  // 0x210
    void* p238;                             // 0x238
    void* p240;                             // 0x240
    bool b248;                              // 0x248
    char unk0x249[0x250 - 0x249];
};
#pragma pack(pop)

inline Object_140CD61E0* Construct_140CD61E0(Object_140CD61E0* pThis, void* pFirst, void* pSecond)
{
    Object_14066E350(pThis, pFirst, pSecond);
    pThis->pVtbl = g_0000000141797D88;
    pThis->n168 = 255;
    pThis->n16C = 255;
    pThis->n170 = 255;
    pThis->n174 = 255;
    pThis->n178 = 255;
    pThis->n17C = 255;
    pThis->n180 = 255;
    pThis->n184 = 255;
    pThis->n188 = 255;
    pThis->n18C = 255;
    pThis->n190 = 255;
    pThis->n194 = 255;
    pThis->t198.Init();
    pThis->t1C0.Init();
    pThis->t1E8.Init();
    pThis->t210.Init();
    pThis->p238 = 0;
    pThis->p240 = 0;
    pThis->b248 = false;
    return pThis;
}

// Allocates the 0x250-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x0000000140CD61E0
Object_140CD61E0* sub_0000000140CD61E0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140CD61E0*>((char*)&g_0000000141A87F18)->Alloc(0x250, 4);
    return pMemory ? Construct_140CD61E0((Object_140CD61E0*)pMemory, pFirst, pSecond) : 0;
}
