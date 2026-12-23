struct Allocator_1401F0980
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_00000001417211F0[];   // 0x00000001417211F0
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

#pragma pack(push, 4)
struct Object_1401F0980
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    void* p168;                             // 0x168
    void* p170;                             // 0x170
    void* a178[12];                         // 0x178
    char unk0x1D8[0x1E0 - 0x1D8];
};
#pragma pack(pop)

inline Object_1401F0980* Construct_1401F0980(Object_1401F0980* pThis, void* pFirst, void* pSecond)
{
    Object_14066E350(pThis, pFirst, pSecond);
    pThis->pVtbl = g_00000001417211F0;
    pThis->p168 = 0;
    pThis->p170 = 0;
    memset(pThis->a178, 0, sizeof(pThis->a178));
    return pThis;
}

// Allocates the 0x1E0-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x00000001401F0980
Object_1401F0980* sub_00000001401F0980(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_1401F0980*>((char*)&g_0000000141A87F18)->Alloc(0x1E0, 4);
    return pMemory ? Construct_1401F0980((Object_1401F0980*)pMemory, pFirst, pSecond) : 0;
}
