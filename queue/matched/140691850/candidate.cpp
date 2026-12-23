struct Allocator_140691850
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_0000000141741278[];   // 0x0000000141741278
void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350
// iblis: differs the caller passes the constructor its two arguments, which its body may never read

struct Tail_140691850 { float f0; float f4; int n8; };
#pragma pack(push, 4)
struct Object_140691850
{
    const void* volatile pVtbl;             // 0x000 (volatile: the original keeps the order of this store and the members set after it)
    char unk0x008[0x168 - 0x8];
    void* p168;                             // 0x168
    Tail_140691850 t170;                    // 0x170
    char unk0x17C[4];
    void* p180;                             // 0x180
    unsigned long long n188;                // 0x188
    unsigned long long n190;                // 0x190
    char unk0x198[0x1B8 - 0x198];
    int n1B8;                               // 0x1B8
    int n1BC;                               // 0x1BC
};
#pragma pack(pop)

inline Object_140691850* Construct_140691850(Object_140691850* pThis, void* pFirst, void* pSecond)
{
    Object_14066E350(pThis, pFirst, pSecond);
    pThis->pVtbl = g_0000000141741278;
    pThis->p168 = 0;
    pThis->p180 = 0;
    pThis->t170 = { 1.0f, 2.0f, 0 };
    pThis->n188 = 0x165A0BC00;
    *(int volatile*)&pThis->n1B8 = 0;
    pThis->n190 = 1;
    return pThis;
}

// Allocates the 0x1C0-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x0000000140691850
Object_140691850* sub_0000000140691850(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140691850*>((char*)&g_0000000141A87F18)->Alloc(0x1C0, 4);
    return pMemory ? Construct_140691850((Object_140691850*)pMemory, pFirst, pSecond) : 0;
}
