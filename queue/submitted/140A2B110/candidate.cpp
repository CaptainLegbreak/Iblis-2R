// Copies nCount source descriptors into the heap's table, one at a time, starting at the slot the table index and
// offset give, and clears the matching cached entries.
struct D3D12CpuHandle_140A2B110
{
    unsigned long long ptr;
};

struct ID3D12Device_140A2B110
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void __stdcall CopyDescriptorsSimple(unsigned int nCount, D3D12CpuHandle_140A2B110 tDest,
                                                 D3D12CpuHandle_140A2B110 tSource, int nType);   // slot 24
};

struct HeapDesc_140A2B110
{
    char unk0x00[0xF0];
    int nType;                              // 0xF0
    char unk0xF4[4];
    unsigned int nIncrement;                // 0xF8
};

struct Heap_140A2B110
{
    char unk0x00[8];
    HeapDesc_140A2B110* pDesc;              // 0x08
    unsigned long long nBase;               // 0x10
    char unk0x18[0x38 - 0x18];
    unsigned int* pTableStarts;             // 0x38
    char unk0x40[8];
    void** ppCached;                        // 0x48
};

struct Descriptor_140A2B110
{
    void* p00;
    D3D12CpuHandle_140A2B110 tHandle;       // 0x08
};

struct Context_140A2B110
{
    char unk0x00[0x68];
    ID3D12Device_140A2B110* pDevice;        // 0x68
};

// One descriptor copied through the device.
inline void CopyDescriptor_140A2B110(ID3D12Device_140A2B110* pDevice, D3D12CpuHandle_140A2B110 tDest,
                                     D3D12CpuHandle_140A2B110 tSource, int nType)
{
    pDevice->CopyDescriptorsSimple(1, tDest, tSource, nType);
}

// 0x0000000140A2B110
void sub_0000000140A2B110(Context_140A2B110* pThis, Heap_140A2B110* pHeap, unsigned int nTable, int nOffset,
                          unsigned int nCount, Descriptor_140A2B110** ppSources)
{
    unsigned int nFirst = pHeap->pTableStarts[nTable] + nOffset;
    unsigned int nIncrement = pHeap->pDesc->nIncrement;
    D3D12CpuHandle_140A2B110 tDest = { pHeap->nBase + nIncrement * nFirst };
    for (unsigned int i = 0; i < nCount; ++i)
    {
        CopyDescriptor_140A2B110(pThis->pDevice, tDest, ppSources[i]->tHandle, pHeap->pDesc->nType);
        tDest.ptr += nIncrement;
        pHeap->ppCached[i + nFirst] = nullptr;
    }
}
