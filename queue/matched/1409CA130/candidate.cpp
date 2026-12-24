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

extern const char g_000000014167C660[]; // 0x000000014167C660
struct Release_1409CA130{virtual void Slot0();virtual void Slot1();virtual void Release();};
struct Object_1409CA130{const void* pVtbl;char unk8[0x20];void* p28;Release_1409CA130* p30;char unk38[0x20];Release_1409CA130* p58;};
struct Object_1409CA950;
void sub_00000001409CA950(Object_1409CA950* self);   // 0x00000001409CA950
// 0x00000001409CA130
Object_1409CA130* sub_00000001409CA130(Object_1409CA130* pThis,unsigned int nFlags){pThis->pVtbl=g_000000014167C660;if(pThis->p58){pThis->p58->Release();pThis->p58=nullptr;}if(pThis->p30){pThis->p30->Release();pThis->p30=nullptr;}pThis->p28=nullptr;sub_00000001409CA950((Object_1409CA950*)pThis);if(nFlags&1)GetAllocator()->Free(pThis);return pThis;}
