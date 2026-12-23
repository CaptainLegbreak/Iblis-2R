struct Allocator_14019C350
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_000000014171E730[];   // 0x000000014171E730
void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

#pragma pack(push, 4)
struct Object_14019C350
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    int n168;                               // 0x168
    char unk0x16C[0x170 - 0x16C];
    void* p170;                             // 0x170
    void* p178;                             // 0x178
    int n180;                               // 0x180
    char unk0x184[0x18C - 0x184];
    int n18C;                               // 0x18C
    int n190;                               // 0x190
    int n194;                               // 0x194
    int n198;                               // 0x198
    int n19C;                               // 0x19C
    int n1A0;                               // 0x1A0
    int n1A4;                               // 0x1A4
    int n1A8;                               // 0x1A8
    int n1AC;                               // 0x1AC
    int n1B0;                               // 0x1B0
    int n1B4;                               // 0x1B4
    int n1B8;                               // 0x1B8
    int n1BC;                               // 0x1BC
    int n1C0;                               // 0x1C0
    int n1C4;                               // 0x1C4
    int n1C8;                               // 0x1C8
    int n1CC;                               // 0x1CC
    int n1D0;                               // 0x1D0
    int n1D4;                               // 0x1D4
    int n1D8;                               // 0x1D8
    char unk0x1DC[0x1E0 - 0x1DC];
};
#pragma pack(pop)

inline Object_14019C350* Construct_14019C350(Object_14019C350* pThis, void* pFirst, void* pSecond)
{
    Object_14066E350(pThis, pFirst, pSecond);
    pThis->pVtbl = g_000000014171E730;
    pThis->n168 = -1;
    pThis->p170 = 0;
    pThis->p178 = 0;
    pThis->n180 = 0;
    pThis->n18C = 255;
    pThis->n190 = 255;
    pThis->n194 = 255;
    pThis->n198 = 255;
    pThis->n19C = 255;
    pThis->n1A0 = 255;
    pThis->n1A4 = 255;
    pThis->n1A8 = 255;
    pThis->n1AC = 255;
    pThis->n1B0 = 255;
    pThis->n1B4 = 255;
    pThis->n1B8 = 255;
    pThis->n1BC = 255;
    pThis->n1C0 = 255;
    pThis->n1C4 = 255;
    pThis->n1C8 = 255;
    pThis->n1CC = 7;
    pThis->n1D0 = 15;
    pThis->n1D4 = 23;
    pThis->n1D8 = 26;
    return pThis;
}

// Allocates the 0x1E0-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x000000014019C350
Object_14019C350* sub_000000014019C350(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_14019C350*>((char*)&g_0000000141A87F18)->Alloc(0x1E0, 4);
    return pMemory ? Construct_14019C350((Object_14019C350*)pMemory, pFirst, pSecond) : 0;
}
