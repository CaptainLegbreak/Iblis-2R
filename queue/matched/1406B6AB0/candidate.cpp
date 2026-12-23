struct Allocator_1406B6AB0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_0000000141745098[];   // 0x0000000141745098
void* sub_0000000140190540(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140190540
// iblis: differs the caller passes the constructor its two arguments, which its body may never read

#pragma pack(push, 4)
struct Object_1406B6AB0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x1A0 - 0x8];
    bool b1A0;                              // 0x1A0
    bool b1A1;                              // 0x1A1
    char unk0x1A2[0x1A8 - 0x1A2];
    void* p1A8;                             // 0x1A8
    void* p1B0;                             // 0x1B0
    void* p1B8;                             // 0x1B8
    bool b1C0;                              // 0x1C0
    char unk0x1C1[0x1C8 - 0x1C1];
    void* p1C8;                             // 0x1C8
    bool b1D0;                              // 0x1D0
    bool b1D1;                              // 0x1D1
    char unk0x1D2[0x1E0 - 0x1D2];
    unsigned long long n1E0;                // 0x1E0
    void* p1E8;                             // 0x1E8
    void* p1F0;                             // 0x1F0
    void* p1F8;                             // 0x1F8
    void* p200;                             // 0x200
    bool b208;                              // 0x208
    bool b209;                              // 0x209
    char unk0x20A[0x210 - 0x20A];
};
#pragma pack(pop)

inline Object_1406B6AB0* Construct_1406B6AB0(Object_1406B6AB0* pThis, void* pFirst, void* pSecond)
{
    sub_0000000140190540(pThis, pFirst, pSecond);
    pThis->pVtbl = g_0000000141745098;
    pThis->b1A0 = true;
    pThis->b1A1 = false;
    pThis->p1A8 = 0;
    pThis->p1B0 = 0;
    pThis->p1B8 = 0;
    pThis->b1C0 = true;
    pThis->n1E0 = 0x2540BE400ull;
    pThis->p1E8 = 0;
    pThis->p1F0 = 0;
    pThis->p1F8 = 0;
    pThis->p200 = 0;
    pThis->b208 = false;
    pThis->b209 = false;
    pThis->p1C8 = 0;
    pThis->b1D0 = false;
    pThis->b1D1 = false;
    return pThis;
}

// Allocates the 0x210-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x00000001406B6AB0
Object_1406B6AB0* sub_00000001406B6AB0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_1406B6AB0*>((char*)&g_0000000141A87F18)->Alloc(0x210, 4);
    return pMemory ? Construct_1406B6AB0((Object_1406B6AB0*)pMemory, pFirst, pSecond) : 0;
}
