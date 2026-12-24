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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Map_140B8FBA0;
void sub_0000000140B8FAD0(Map_140B8FBA0* pMap);   // 0x0000000140B8FAD0
struct Map_140063F50;
void sub_0000000140063F50(Map_140063F50* pMap);   // 0x0000000140063F50
void sub_0000000140B8FBA0(Map_140B8FBA0* pMap);   // 0x0000000140B8FBA0
void sub_0000000140084B00(char* p0);   // 0x0000000140084B00
// iblis: differs this caller passes only the object (rcx); the longer declarations come from other call sites
extern char g_0000000141717598[];   // 0x0000000141717598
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
// 0x0000000140BB2030
void* sub_0000000140BB2030(void* pObject, unsigned int nFlags)
{
    sub_0000000140B8FAD0((Map_140B8FBA0*)(reinterpret_cast<char*>(pObject) + 0x80));
    sub_0000000140063F50((Map_140063F50*)(reinterpret_cast<char*>(pObject) + 0x60));
    sub_0000000140B8FBA0((Map_140B8FBA0*)(reinterpret_cast<char*>(pObject) + 0x40));
    sub_0000000140084B00(reinterpret_cast<char*>(pObject) + 0x20);
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_0000000141717598;
    (*reinterpret_cast<IInterface140C2CF20_40**>(reinterpret_cast<char*>(pObject) + 0x10))->Call(*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pObject) + 0x8));
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
