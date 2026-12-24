struct Allocator_140C88B70
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416AE518[];   // 0x00000001416AE518
void* sub_0000000140603A00(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140603A00
// iblis: differs the caller passes the constructor its two arguments, which its body may never read

#pragma pack(push, 4)
struct Object_140C88B70
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x558 - 0x8];
    int n558;                               // 0x558
    int n55C;                               // 0x55C
    int n560;                               // 0x560
    int n564;                               // 0x564
    int n568;                               // 0x568
    int n56C;                               // 0x56C
    int n570;                               // 0x570
    int n574;                               // 0x574
    int n578;                               // 0x578
    int n57C;                               // 0x57C
    int n580;                               // 0x580
    int n584;                               // 0x584
    int n588;                               // 0x588
    int n58C;                               // 0x58C
    int n590;                               // 0x590
    int n594;                               // 0x594
    int n598;                               // 0x598
    int n59C;                               // 0x59C
    int n5A0;                               // 0x5A0
    char unk0x5A4[0x5A8 - 0x5A4];
    void* p5A8;                             // 0x5A8
    void* p5B0;                             // 0x5B0
    void* p5B8;                             // 0x5B8
    void* p5C0;                             // 0x5C0
};
#pragma pack(pop)

inline Object_140C88B70* Construct_140C88B70(Object_140C88B70* pThis, void* pFirst, void* pSecond)
{
    sub_0000000140603A00(pThis, pFirst, pSecond);
    pThis->pVtbl = g_00000001416AE518;
    pThis->n558 = 255;
    pThis->n55C = 255;
    pThis->n560 = 255;
    pThis->n564 = 255;
    pThis->n568 = 255;
    pThis->n56C = 255;
    pThis->n570 = 255;
    pThis->n574 = 255;
    pThis->n578 = 255;
    pThis->n57C = 255;
    pThis->n580 = 255;
    pThis->n584 = 255;
    pThis->n588 = 255;
    pThis->n58C = 255;
    pThis->n590 = 255;
    pThis->n594 = 255;
    pThis->n598 = 1056293519;
    pThis->n59C = 1042536202;
    pThis->n5A0 = 69;
    pThis->p5A8 = 0;
    pThis->p5B0 = 0;
    pThis->p5B8 = 0;
    pThis->p5C0 = 0;
    return pThis;
}

// Allocates the 0x5C8-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x0000000140C88B70
Object_140C88B70* sub_0000000140C88B70(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140C88B70*>((char*)&g_0000000141998D18)->Alloc(0x5C8, 4);
    return pMemory ? Construct_140C88B70((Object_140C88B70*)pMemory, pFirst, pSecond) : 0;
}
