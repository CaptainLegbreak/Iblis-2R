struct Allocator_1401A4C40
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_000000014171EBF0[];   // 0x000000014171EBF0
void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

#pragma pack(push, 4)
struct Object_1401A4C40
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    int n168;                               // 0x168
    int n16C;                               // 0x16C
    int n170;                               // 0x170
    int n174;                               // 0x174
    int n178;                               // 0x178
    int n17C;                               // 0x17C
    bool b180;                              // 0x180
    char unk0x181[0x184 - 0x181];
    int n184;                               // 0x184
    int n188;                               // 0x188
    int n18C;                               // 0x18C
    int n190;                               // 0x190
    int n194;                               // 0x194
    int n198;                               // 0x198
    float f19C;                             // 0x19C
    int n1A0;                               // 0x1A0
    int n1A4;                               // 0x1A4
    int n1A8;                               // 0x1A8
    int n1AC;                               // 0x1AC
    int n1B0;                               // 0x1B0
    int n1B4;                               // 0x1B4
    int n1B8;                               // 0x1B8
    int n1BC;                               // 0x1BC
    int n1C0;                               // 0x1C0
    bool b1C4;                              // 0x1C4
    char unk0x1C5[0x1C8 - 0x1C5];
    void* p1C8;                             // 0x1C8
    void* p1D0;                             // 0x1D0
    void* p1D8;                             // 0x1D8
    void* p1E0;                             // 0x1E0
};
#pragma pack(pop)

inline Object_1401A4C40* Construct_1401A4C40(Object_1401A4C40* pThis, void* pFirst, void* pSecond)
{
    Object_14066E350(pThis, pFirst, pSecond);
    pThis->pVtbl = g_000000014171EBF0;
    pThis->n168 = 7;
    pThis->n16C = 16;
    pThis->n170 = 0;
    pThis->n174 = 0;
    pThis->n178 = 0;
    pThis->n17C = 0;
    pThis->b180 = false;
    pThis->n184 = 0;
    pThis->n188 = 0;
    pThis->n18C = 0;
    pThis->n190 = 0;
    pThis->n194 = 0;
    pThis->n198 = 0;
    pThis->f19C = 0.5f;
    pThis->n1A0 = 0;
    pThis->n1A4 = 255;
    pThis->n1A8 = 255;
    pThis->n1AC = 255;
    pThis->n1B0 = 255;
    pThis->n1B4 = 255;
    pThis->n1B8 = 255;
    pThis->n1BC = 255;
    pThis->n1C0 = 255;
    pThis->b1C4 = false;
    pThis->p1C8 = 0;
    pThis->p1D0 = 0;
    pThis->p1D8 = 0;
    pThis->p1E0 = 0;
    return pThis;
}

// Allocates the 0x1E8-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x00000001401A4C40
Object_1401A4C40* sub_00000001401A4C40(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_1401A4C40*>((char*)&g_0000000141A87F18)->Alloc(0x1E8, 4);
    return pMemory ? Construct_1401A4C40((Object_1401A4C40*)pMemory, pFirst, pSecond) : 0;
}
