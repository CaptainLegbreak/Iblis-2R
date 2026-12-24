struct Allocator_1401AE250
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_0000000141634FA0[];   // 0x0000000141634FA0
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10

#pragma pack(push, 4)
struct Object_1401AE250
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    void* p168;                             // 0x168
    void* p170;                             // 0x170
    void* a178[12];                         // 0x178
    char unk0x1D8[0x1E0 - 0x1D8];
};
#pragma pack(pop)

inline Object_1401AE250* Construct_1401AE250(Object_1401AE250* pThis, void* pFirst, void* pSecond)
{
    Object_1405FEA10(pThis, pFirst, pSecond);
    pThis->pVtbl = g_0000000141634FA0;
    pThis->p168 = 0;
    pThis->p170 = 0;
    memset(pThis->a178, 0, sizeof(pThis->a178));
    return pThis;
}

// Allocates the 0x1E0-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x00000001401AE250
Object_1401AE250* sub_00000001401AE250(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_1401AE250*>((char*)&g_0000000141998D18)->Alloc(0x1E0, 4);
    return pMemory ? Construct_1401AE250((Object_1401AE250*)pMemory, pFirst, pSecond) : 0;
}
