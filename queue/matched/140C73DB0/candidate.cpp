struct Allocator_140C73DB0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416ABF78[];   // 0x00000001416ABF78
void* sub_00000001401597E0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001401597E0
// iblis: differs the caller passes the constructor its two arguments, which its body may never read

#pragma pack(push, 4)
struct Object_140C73DB0
{
    const void* volatile pVtbl;             // 0x000 (volatile: the original keeps the order of this store and the members set after it)
    char unk0x008[0x1A0 - 0x8];
    void* p1A0;                             // 0x1A0
    void* p1A8;                             // 0x1A8
    void* p1B0;                             // 0x1B0
    void* p1B8;                             // 0x1B8
    void* p1C0;                             // 0x1C0
    void* p1C8;                             // 0x1C8
};
#pragma pack(pop)

inline Object_140C73DB0* Construct_140C73DB0(Object_140C73DB0* pThis, void* pFirst, void* pSecond)
{
    sub_00000001401597E0(pThis, pFirst, pSecond);
    pThis->p1A0 = 0;
    pThis->p1A8 = 0;
    pThis->p1B0 = 0;
    pThis->p1B8 = 0;
    pThis->p1C0 = 0;
    pThis->pVtbl = g_00000001416ABF78;
    pThis->p1C8 = 0;
    return pThis;
}

// Allocates the 0x1D0-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x0000000140C73DB0
Object_140C73DB0* sub_0000000140C73DB0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140C73DB0*>((char*)&g_0000000141998D18)->Alloc(0x1D0, 4);
    return pMemory ? Construct_140C73DB0((Object_140C73DB0*)pMemory, pFirst, pSecond) : 0;
}
