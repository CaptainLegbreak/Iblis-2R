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

extern const char g_00000001417698E0[]; // 0x00000001417698E0
struct Release_140A3CE20{virtual void Slot0();virtual void Slot1();virtual void Release();};
struct Object_140A3CE20{const void* pVtbl;char unk8[0x20];void* p28;Release_140A3CE20* p30;char unk38[0x20];Release_140A3CE20* p58;};
struct Object_140A3D640;
void sub_0000000140A3D640(Object_140A3D640* self);   // 0x0000000140A3D640
// 0x0000000140A3CE20
Object_140A3CE20* sub_0000000140A3CE20(Object_140A3CE20* pThis,unsigned int nFlags){pThis->pVtbl=g_00000001417698E0;if(pThis->p58){pThis->p58->Release();pThis->p58=nullptr;}if(pThis->p30){pThis->p30->Release();pThis->p30=nullptr;}pThis->p28=nullptr;sub_0000000140A3D640((Object_140A3D640*)pThis);if(nFlags&1)GetAllocator()->Free(pThis);return pThis;}
