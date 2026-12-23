typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new[](size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct Allocator_14019C350
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_0000000141799408[];   // 0x0000000141799408
void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

struct Slot_140CF1170
{
    char aData[0x28];

    Slot_140CF1170();   // 0x000000014005EF60
};

struct Object_140CF1170
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x8C - 0x8];
    bool b8C;                               // 0x08C
    char unk0x08D[0x168 - 0x8D];
    void* p168;                             // 0x168
    bool b170;                              // 0x170
    char unk0x171[0x178 - 0x171];
    Slot_140CF1170 aSlots[15];              // 0x178
    void* p3D0;                             // 0x3D0
    void* p3D8;                             // 0x3D8
    void* p3E0;                             // 0x3E0
    void* p3E8;                             // 0x3E8
    void* p3F0;                             // 0x3F0
    bool b3F8;                              // 0x3F8
    char unk0x3F9[0x400 - 0x3F9];
};

inline Object_140CF1170* Construct_140CF1170(Object_140CF1170* pThis, void* pFirst, void* pSecond)
{
    Object_14066E350(pThis, pFirst, pSecond);
    pThis->pVtbl = g_0000000141799408;
    pThis->p168 = 0;
    pThis->b170 = false;
    new (pThis->aSlots) Slot_140CF1170[15];
    pThis->p3D0 = 0;
    pThis->p3D8 = 0;
    pThis->p3E0 = 0;
    pThis->p3E8 = 0;
    pThis->p3F0 = 0;
    pThis->b3F8 = false;
    pThis->b8C = true;
    return pThis;
}

// Allocates the 0x400-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members (its 15 slots built by 0x14005EF60). Null when the allocation fails.
// 0x0000000140CF1170
Object_140CF1170* sub_0000000140CF1170(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_14019C350*>((char*)&g_0000000141A87F18)->Alloc(0x400, 4);
    return pMemory ? Construct_140CF1170((Object_140CF1170*)pMemory, pFirst, pSecond) : 0;
}
