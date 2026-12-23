struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Map_140C0A870;
void sub_0000000140C0A7A0(Map_140C0A870* pMap);   // 0x0000000140C0A7A0
struct Map_140069240;
void sub_0000000140069240(Map_140069240* pMap);   // 0x0000000140069240
void sub_0000000140C0A870(Map_140C0A870* pMap);   // 0x0000000140C0A870
void sub_0000000140095510(char* p0);   // 0x0000000140095510
// iblis: differs this caller passes only the object (rcx); the longer declarations come from other call sites
extern const char g_00000001418044C8[];   // 0x00000001418044C8
struct IInterface140C2CF20_40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Call(unsigned int nArg);   // +0x40
};

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140C2CF20
void* sub_0000000140C2CF20(void* pObject, unsigned int nFlags)
{
    sub_0000000140C0A7A0((Map_140C0A870*)(reinterpret_cast<char*>(pObject) + 0x80));
    sub_0000000140069240((Map_140069240*)(reinterpret_cast<char*>(pObject) + 0x60));
    sub_0000000140C0A870((Map_140C0A870*)(reinterpret_cast<char*>(pObject) + 0x40));
    sub_0000000140095510(reinterpret_cast<char*>(pObject) + 0x20);
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_00000001418044C8;
    (*reinterpret_cast<IInterface140C2CF20_40**>(reinterpret_cast<char*>(pObject) + 0x10))->Call(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pObject) + 0x8));
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
