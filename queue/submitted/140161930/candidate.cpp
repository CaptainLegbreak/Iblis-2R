struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

void sub_0000000140663DD0(char* pThis);   // 0x0000000140663DD0
// iblis: differs this caller passes only the object; the other declarations list registers the destructor never reads
struct Instance_1415B0940;
extern Instance_1415B0940* g_0000000141E128A8;   // 0x0000000141E128A8

// Installs the new object and destroys and frees the one it replaces.
// 0x0000000140161930
void sub_0000000140161930(void* pUnused, Instance_1415B0940* pNew)
{
    Instance_1415B0940* pOld = g_0000000141E128A8;
    g_0000000141E128A8 = pNew;
    if (pOld)
    {
        sub_0000000140663DD0((char*)pOld);
        GetAllocator()->Free(pOld);
    }
}
