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
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8

// The inlined operator new: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
        g_pAllocator = pAllocator;
    }
    return pAllocator;
}


struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Owner_000000014131F210;
void sub_000000014131F210(Owner_000000014131F210* pThis);   // 0x000000014131F210
extern const char g_00000001417F81F8[]; // 0x00000001417F81F8
struct Owner_14139AEA0{virtual void Slot0();virtual void Remove(void*);};
struct Object_14139AEA0{const void* pVtbl;Owner_14139AEA0* pOwner;void* pMemory;unsigned long long n18;long long nSize;char unk28[16];char member38[8];};
// 0x000000014139AEA0
Object_14139AEA0* sub_000000014139AEA0(Object_14139AEA0* pThis,unsigned int nFlags){sub_000000014131F210((Owner_000000014131F210*)pThis->member38);pThis->pVtbl=g_00000001417F81F8;pThis->pOwner->Remove(pThis);if(pThis->nSize>=0){void* p=pThis->pMemory;sub_0000000140BB4BD0()->Free(p);}if(nFlags&1)GetAllocator()->Free(pThis);return pThis;}
