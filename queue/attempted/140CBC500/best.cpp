struct Allocator_140CBC500
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141998D18[];   // 0x0000000141998D18
extern const char g_00000001416B11A0[];   // 0x00000001416B11A0
void* sub_0000000140603A00(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140603A00
// iblis: differs the caller passes the constructor its two arguments, which its body may never read

// A string with a 16-byte inline buffer; the top bit of its capacity says the storage is its own buffer.
struct String_140CBC500
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[16];                       // 0x18

    void Init()
    {
        pData = aInline;
        nSize = 0;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }

    void InitFirst()
    {
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        nSize = 0;
        pData[0] = 0;
    }

};

#pragma pack(push, 4)
struct Object_140CBC500
{
    const void* pVtbl;
    char unk0x008[0x558 - 0x8];
    int n558;                               // 0x558
    char unk0x55C[0x560 - 0x55C];
    String_140CBC500 t560;                  // 0x560
    String_140CBC500 t588;                  // 0x588
    int n5B0;                               // 0x5B0
    float f5B4;                             // 0x5B4
    String_140CBC500 t5B8;                  // 0x5B8
    String_140CBC500 t5E0;                  // 0x5E0
    int n608;                               // 0x608
    float f60C;                             // 0x60C
    String_140CBC500 t610;                  // 0x610
    String_140CBC500 t638;                  // 0x638
    int n660;                               // 0x660
    float f664;                             // 0x664
    String_140CBC500 t668;                  // 0x668
    String_140CBC500 t690;                  // 0x690
    int n6B8;                               // 0x6B8
    float f6BC;                             // 0x6BC
    String_140CBC500 t6C0;                  // 0x6C0
    String_140CBC500 t6E8;                  // 0x6E8
    int n710;                               // 0x710
    float f714;                             // 0x714
    void* p718;                             // 0x718
    void* p720;                             // 0x720
};
#pragma pack(pop)

inline Object_140CBC500* Construct_140CBC500(Object_140CBC500* pThis, void* pFirst, void* pSecond)
{
    sub_0000000140603A00(pThis, pFirst, pSecond);
    pThis->pVtbl = g_00000001416B11A0;
    pThis->n558 = 0;
    pThis->t560.InitFirst();
    pThis->t588.Init();
    pThis->n5B0 = 0;
    pThis->f5B4 = 1.0f;
    pThis->t5B8.Init();
    pThis->t5E0.Init();
    pThis->n608 = 0;
    pThis->f60C = 1.0f;
    pThis->t610.Init();
    pThis->t638.Init();
    pThis->n660 = 0;
    pThis->f664 = 1.0f;
    pThis->t668.Init();
    pThis->t690.Init();
    pThis->n6B8 = 0;
    pThis->f6BC = 1.0f;
    pThis->t6C0.Init();
    pThis->t6E8.Init();
    pThis->n710 = 0;
    pThis->f714 = 1.0f;
    pThis->p718 = 0;
    pThis->p720 = 0;
    return pThis;
}

// Allocates the 0x728-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x0000000140CBC500
Object_140CBC500* sub_0000000140CBC500(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140CBC500*>(g_0000000141998D18)->Alloc(0x728, 4);
    return pMemory ? Construct_140CBC500((Object_140CBC500*)pMemory, pFirst, pSecond) : 0;
}
