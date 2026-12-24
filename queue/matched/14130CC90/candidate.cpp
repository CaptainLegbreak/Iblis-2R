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
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448

// The inlined operator new: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
        g_pAllocator = pAllocator;
    }
    return pAllocator;
}


struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
void sub_000000014130CD30(void*); // 0x000000014130CD30
extern const char g_000000014170ABE8[]; // 0x000000014170ABE8
struct Owner_14130CC90{virtual void Slot0();virtual void Remove(void*);};
struct Object_14130CC90{const void* pVtbl;Owner_14130CC90* pOwner;void* pMemory;unsigned long long n18;long long nSize;char unk28[16];char member38[8];};
// 0x000000014130CC90
Object_14130CC90* sub_000000014130CC90(Object_14130CC90* pThis,unsigned int nFlags){sub_000000014130CD30(pThis->member38);pThis->pVtbl=g_000000014170ABE8;pThis->pOwner->Remove(pThis);if(pThis->nSize>=0){void* p=pThis->pMemory;sub_0000000140B3AC60()->Free(p);}if(nFlags&1)GetAllocator()->Free(pThis);return pThis;}
