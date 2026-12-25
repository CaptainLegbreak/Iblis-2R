struct Allocator_140C7DAF0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416ACD88[];   // 0x00000001416ACD88
void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10
// iblis: differs the caller passes the constructor its two arguments, which its body may never read

#pragma pack(push, 4)
struct Object_140C7DAF0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x8D - 0x8];
    bool b8D;                               // 0x08D
    char unk0x08E[0x168 - 0x8E];
    void* p168;                             // 0x168
    void* p170;                             // 0x170
    void* p178;                             // 0x178
    bool b180;                              // 0x180
    char unk0x181[7];
    void* p188;                             // 0x188
    void* p190;                             // 0x190
    void* p198;                             // 0x198
    void* p1A0;                             // 0x1A0
    void* p1A8;                             // 0x1A8
};
#pragma pack(pop)

inline Object_140C7DAF0* Construct_140C7DAF0(Object_140C7DAF0* pThis, void* pFirst, void* pSecond)
{
    Object_1405FEA10(pThis, pFirst, pSecond);
pThis->p168 = 0; pThis->p170 = 0; pThis->p178 = 0; pThis->b180 = true; pThis->p188 = 0; pThis->b8D = true; pThis->p190 = 0; pThis->p198 = 0; pThis->pVtbl = g_00000001416ACD88; pThis->p1A0 = 0; pThis->p1A8 = 0;    return pThis;
}

// Allocates the 0x1B8-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x0000000140C7DAF0
Object_140C7DAF0* sub_0000000140C7DAF0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140C7DAF0*>((char*)&g_0000000141998D18)->Alloc(0x1B8, 4);
    return pMemory ? Construct_140C7DAF0((Object_140C7DAF0*)pMemory, pFirst, pSecond) : 0;
}
