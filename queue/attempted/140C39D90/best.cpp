struct Allocator_140C39D90
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416A7598[];   // 0x00000001416A7598
void* sub_00000001405E8120(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405E8120
// iblis: differs the caller passes the constructor its two arguments, which its body may never read

#pragma pack(push, 4)
struct Object_140C39D90
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x200 - 0x8];
    void* p200;                             // 0x200
    int n208;                               // 0x208
    int n20C;                               // 0x20C
    unsigned long long n210;                // 0x210
    int n218;                               // 0x218
    int n21C;                               // 0x21C
    void* p220;                             // 0x220
    void* p228;                             // 0x228
    void* p230;                             // 0x230
    void* p238;                             // 0x238
    void* p240;                             // 0x240
    void* p248;                             // 0x248
};
#pragma pack(pop)

inline Object_140C39D90* Construct_140C39D90(Object_140C39D90* pThis, void* pFirst, void* pSecond)
{
    sub_00000001405E8120(pThis, pFirst, pSecond);
    pThis->pVtbl = g_00000001416A7598;
    pThis->p200 = 0;
    pThis->n208 = 0;
    pThis->n20C = 15;
    pThis->n210 = 0x3ull;
    pThis->n218 = 94;
    pThis->n21C = 190;
    pThis->p220 = 0;
    pThis->p228 = 0;
    pThis->p230 = 0;
    pThis->p238 = 0;
    pThis->p240 = 0;
    pThis->p248 = 0;
    return pThis;
}

// Allocates the 0x250-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x0000000140C39D90
Object_140C39D90* sub_0000000140C39D90(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140C39D90*>((char*)&g_0000000141998D18)->Alloc(0x250, 4);
    return pMemory ? Construct_140C39D90((Object_140C39D90*)pMemory, pFirst, pSecond) : 0;
}
