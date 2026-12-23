struct Allocator_140CFF8D0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_000000014179A1E0[];   // 0x000000014179A1E0
void* sub_0000000140666EE0(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140666EE0
// iblis: differs the caller passes the constructor its two arguments, which its body may never read

#pragma pack(push, 4)
struct Object_140CFF8D0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x88 - 0x8];
    void* p088;                             // 0x088
    int n090;                               // 0x090
    float f094;                             // 0x094
    int n098;                               // 0x098
    int n09C;                               // 0x09C
    int n0A0;                               // 0x0A0
    int n0A4;                               // 0x0A4
    bool b0A8;                              // 0x0A8
    char unk0x0A9[0xB0 - 0xA9];
    bool b0B0;                              // 0x0B0
    char unk0x0B1[0xB4 - 0xB1];
    float f0B4;                             // 0x0B4
    char unk0x0B8[0xC0 - 0xB8];
    void* p0C0;                             // 0x0C0
    int n0C8;                               // 0x0C8
    float f0CC;                             // 0x0CC
    int n0D0;                               // 0x0D0
    int n0D4;                               // 0x0D4
    int n0D8;                               // 0x0D8
    float f0DC;                             // 0x0DC
    float f0E0;                             // 0x0E0
    int n0E4;                               // 0x0E4
    int n0E8;                               // 0x0E8
    bool b0EC;                              // 0x0EC
    char unk0x0ED[0xF0 - 0xED];
};
#pragma pack(pop)

inline Object_140CFF8D0* Construct_140CFF8D0(Object_140CFF8D0* pThis, void* pFirst, void* pSecond)
{
    sub_0000000140666EE0(pThis, pFirst, pSecond);
    pThis->p088 = 0;
    pThis->n090 = 0;
    pThis->f094 = 1.0f;
    pThis->n098 = 0;
    pThis->n09C = 0;
    pThis->n0A0 = 0;
    pThis->n0A4 = 0;
    pThis->b0A8 = false;
    pThis->b0B0 = false;
    pThis->pVtbl = g_000000014179A1E0;
    pThis->f0B4 = 1.0f;
    pThis->p0C0 = 0;
    pThis->n0C8 = 0;
    pThis->f0CC = 1.0f;
    pThis->n0D0 = 0;
    pThis->n0D4 = 0;
    pThis->n0D8 = 0;
    pThis->f0DC = 1.0f;
    pThis->f0E0 = 1.0f;
    pThis->n0E4 = 0;
    pThis->n0E8 = 0;
    pThis->b0EC = false;
    return pThis;
}

// Allocates the 0xF0-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x0000000140CFF8D0
Object_140CFF8D0* sub_0000000140CFF8D0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140CFF8D0*>((char*)&g_0000000141A87F18)->Alloc(0xF0, 4);
    return pMemory ? Construct_140CFF8D0((Object_140CFF8D0*)pMemory, pFirst, pSecond) : 0;
}
