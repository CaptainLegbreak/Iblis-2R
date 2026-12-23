struct Allocator_140CF6B50
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_00000001417996A8[];   // 0x00000001417996A8
void* sub_0000000140190540(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140190540
// iblis: differs the caller passes the constructor its two arguments, which its body may never read

#pragma pack(push, 4)
struct Object_140CF6B50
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

inline Object_140CF6B50* Construct_140CF6B50(Object_140CF6B50* pThis, void* pFirst, void* pSecond)
{
    sub_0000000140190540(pThis, pFirst, pSecond);
    pThis->p1A0 = 0;
    pThis->p1A8 = 0;
    pThis->p1B0 = 0;
    pThis->p1B8 = 0;
    pThis->p1C0 = 0;
    pThis->pVtbl = g_00000001417996A8;
    pThis->p1C8 = 0;
    return pThis;
}

// Allocates the 0x1D0-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x0000000140CF6B50
Object_140CF6B50* sub_0000000140CF6B50(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140CF6B50*>((char*)&g_0000000141A87F18)->Alloc(0x1D0, 4);
    return pMemory ? Construct_140CF6B50((Object_140CF6B50*)pMemory, pFirst, pSecond) : 0;
}
