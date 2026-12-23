struct Allocator_140D0C610
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_000000014179BCC0[];   // 0x000000014179BCC0
void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

// An empty list: no root, both ends point at the list itself.
struct List_140D0C610
{
    void* pRoot;                            // 0x00
    List_140D0C610* pFirst;                 // 0x08
    List_140D0C610* pLast;                  // 0x10
    bool bFlag;                             // 0x18
    void* pCount;                           // 0x20

    __forceinline void Init()
    {
        pRoot = 0;
        pFirst = this;
        pLast = this;
        bFlag = false;
        pCount = 0;
    }
};

struct Object_140D0C610
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x8D - 0x8];
    bool b8D;                               // 0x08D
    char unk0x08E[0x168 - 0x8E];
    void* p168;                             // 0x168
    void* p170;                             // 0x170
    void* p178;                             // 0x178
    List_140D0C610 t180;                    // 0x180
    void* p1A8;                             // 0x1A8
    List_140D0C610 t1B0;                    // 0x1B0
    void* p1D8;                             // 0x1D8
    void* p1E0;                             // 0x1E0
    void* p1E8;                             // 0x1E8
    void* p1F0;                             // 0x1F0
    void* p1F8;                             // 0x1F8
    char unk0x200[0x208 - 0x200];
};

inline Object_140D0C610* Construct_140D0C610(Object_140D0C610* pThis, void* pFirst, void* pSecond)
{
    Object_14066E350(pThis, pFirst, pSecond);
    pThis->pVtbl = g_000000014179BCC0;
    pThis->p168 = 0;
    pThis->p170 = 0;
    pThis->p178 = 0;
    pThis->t180.Init();
    pThis->p1A8 = 0;
    pThis->t1B0.Init();
    pThis->p1D8 = 0;
    pThis->p1E0 = 0;
    pThis->p1E8 = 0;
    pThis->p1F0 = 0;
    pThis->p1F8 = 0;
    pThis->b8D = true;
    return pThis;
}

// Allocates the 0x208-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members (two empty lists at +0x180 and +0x1B0). Null when the allocation fails.
// 0x0000000140D0C610
Object_140D0C610* sub_0000000140D0C610(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140D0C610*>((char*)&g_0000000141A87F18)->Alloc(0x208, 4);
    return pMemory ? Construct_140D0C610((Object_140D0C610*)pMemory, pFirst, pSecond) : 0;
}
