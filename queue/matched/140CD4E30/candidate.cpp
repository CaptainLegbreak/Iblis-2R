struct Allocator_140CD4E30
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_0000000141797748[];   // 0x0000000141797748
void* sub_0000000140657A60(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140657A60
// iblis: differs the caller passes the constructor its two arguments, which its body may never read

#pragma pack(push, 4)
struct Object_140CD4E30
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

inline Object_140CD4E30* Construct_140CD4E30(Object_140CD4E30* pThis, void* pFirst, void* pSecond)
{
    sub_0000000140657A60(pThis, pFirst, pSecond);
    pThis->pVtbl = g_0000000141797748;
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
// 0x0000000140CD4E30
Object_140CD4E30* sub_0000000140CD4E30(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140CD4E30*>((char*)&g_0000000141A87F18)->Alloc(0x250, 4);
    return pMemory ? Construct_140CD4E30((Object_140CD4E30*)pMemory, pFirst, pSecond) : 0;
}
