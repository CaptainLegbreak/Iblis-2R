struct Object_140B40DC0;
struct Item_140B3D5B0
{
    char unk0x00[0x18];
    Object_140B40DC0* pData;                // 0x18
    char unk0x20[8];
};

struct Table_140B3D5B0
{
    int* pSlots;                            // 0x00
    Item_140B3D5B0* pItems;                 // 0x08
    char unk0x10[0x10];
    unsigned int nSlots;                    // 0x20
    unsigned int nItems;                    // 0x24
};


void sub_0000000140B3D5B0(Table_140B3D5B0*); // 0x0000000140B3D5B0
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
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8

// The inlined operator new: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    IAllocator* pAllocator = g_0000000141F2E780;
    if (!pAllocator)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_0000000141F2E6B8;
        g_0000000141F2E780 = pAllocator;
    }
    return pAllocator;
}

extern const char g_00000001417786F8[]; // 0x00000001417786F8
struct Object_140B3C860 {const void* pVtbl; union Storage {Table_140B3D5B0 table;struct Buffers {void* p8;void* p10;void* p18;IAllocator* p20;} buffers;} storage;};
// 0x0000000140B3C860
Object_140B3C860* sub_0000000140B3C860(Object_140B3C860* pThis,unsigned int nFlags)
{
 sub_0000000140B3D5B0(&pThis->storage.table);
 pThis->storage.buffers.p20->Free(pThis->storage.buffers.p8);
 pThis->storage.buffers.p20->Free(pThis->storage.buffers.p10);
 pThis->storage.buffers.p20->Free(pThis->storage.buffers.p18);
 pThis->pVtbl=g_00000001417786F8;
 if(nFlags&1)GetAllocator()->Free(pThis);
 return pThis;
}
