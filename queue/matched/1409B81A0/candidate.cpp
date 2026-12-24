// Copies the CPU descriptors of nCount views into a descriptor heap's slots for one table entry (its base slot plus
// nFirst), one device copy each, and records each view's GPU-side value in the heap's slot list.

// D3D12_CPU_DESCRIPTOR_HANDLE
struct CpuHandle_1409B81A0
{
    unsigned long long ptr;
};

struct Device_1409B81A0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void CopyDescriptorsSimple(unsigned int nCount, CpuHandle_1409B81A0 tDest, CpuHandle_1409B81A0 tSource,
        int nType);   // slot 24
};

struct View_1409B81A0
{
    char _unk0x00[8];
    CpuHandle_1409B81A0 tCpuHandle;         // 0x08
    char _unk0x10[0x10];
    void* pGpuValue;                        // 0x20
};

struct HeapDesc_1409B81A0
{
    char _unk0x000[0xF0];
    int nType;                              // 0x0F0
    char _unk0x0F4[4];
    unsigned int nStride;                   // 0x0F8
};

struct Heap_1409B81A0
{
    char _unk0x00[8];
    HeapDesc_1409B81A0* pDesc;              // 0x08
    unsigned long long nCpuStart;           // 0x10
    char _unk0x18[0x20];
    unsigned int* pBaseSlots;               // 0x38
    char _unk0x40[8];
    void** ppSlotValues;                    // 0x48
};

struct Renderer_1409B81A0
{
    char _unk0x00[0x68];
    Device_1409B81A0* pDevice;              // 0x68

    void CopyViews(Heap_1409B81A0* pHeap, unsigned int nEntry, int nFirst, unsigned int nCount,
        View_1409B81A0** ppViews);
};

// 0x00000001409B81A0
void Renderer_1409B81A0::CopyViews(Heap_1409B81A0* pHeap, unsigned int nEntry, int nFirst, unsigned int nCount,
    View_1409B81A0** ppViews)
{
    unsigned int nSlot = pHeap->pBaseSlots[nEntry] + nFirst;
    unsigned int nStride = pHeap->pDesc->nStride;
    CpuHandle_1409B81A0 tDest = { nStride * nSlot + pHeap->nCpuStart };
    for (unsigned int i = 0; i < nCount; i++)
    {
        View_1409B81A0* pView = ppViews[i];
        pDevice->CopyDescriptorsSimple(1, tDest, pView->tCpuHandle, pHeap->pDesc->nType);
        pHeap->ppSlotValues[i + nSlot] = pView->pGpuValue;
        tDest.ptr += nStride;
    }
}
