// non-original: a loop that vanishes; it only makes the optimizer go round once more, which decides registers and operand order.
static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
typedef unsigned long long U64;

struct ConstantBufferViewDesc
{
    U64 nBufferLocation;                    // 0x00
    unsigned int nSizeInBytes;              // 0x08
};

struct CpuDescriptorHandle
{
    U64 ptr;                                // 0x00
};

// The device's interface, up to CreateConstantBufferView (slot 17).
struct Device_140A34ED0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual void Slot15(); virtual void Slot16();
    virtual void CreateConstantBufferView(const ConstantBufferViewDesc* pDesc, CpuDescriptorHandle tDestination);   // 0x88
};

struct Renderer_140A34ED0
{
    char unk0x00[0x68];
    Device_140A34ED0* pDevice;              // 0x68
};

struct Range_140A34ED0
{
    unsigned char nType;                    // 0x00
    unsigned int nHeapOffset;               // 0x04
    unsigned int nTableOffset;              // 0x08
    unsigned int unk0x0C;                   // 0x0C

    __forceinline unsigned int Entry(unsigned int n) const { return nTableOffset + n; }
};

struct Set_140A34ED0
{
    Range_140A34ED0* pRanges;               // 0x00
    void* unk0x08;                          // 0x08
    unsigned int nFirstEntry;               // 0x10

    __forceinline unsigned int Entry(const Range_140A34ED0& r) const { return r.nTableOffset + nFirstEntry; }
    __forceinline const Range_140A34ED0& At(unsigned int j) const { return pRanges[j]; }
};

static __forceinline unsigned int TableIndex(const Set_140A34ED0& s, const Range_140A34ED0& r, unsigned int n) { return r.nTableOffset + s.nFirstEntry + n; }
struct Heap_140A34ED0
{
    char unk0x00[0xF8];
    unsigned int nIncrement;                // 0xF8
};

struct HeapOwner_140A34ED0
{
    char unk0x00[0x20];
    Heap_140A34ED0* pHeap;                  // 0x20
};

struct Buffer_140A34ED0
{
    char unk0x00[0x10];
    U64 nAddress;                           // 0x10
};

struct Binding_140A34ED0
{
    Buffer_140A34ED0* pBuffer;              // 0x00
    unsigned int nOffset;                   // 0x08
    unsigned int nSize;                     // 0x0C
    void* unk0x10;                          // 0x10
};

struct Context_140A34ED0
{
    char unk0x000[0x28];
    Renderer_140A34ED0* pRenderer;          // 0x028
    char unk0x030[0x178 - 0x30];
    U64 nDirtySets;                         // 0x178
    char unk0x180[0x198 - 0x180];
    HeapOwner_140A34ED0* pHeapOwner;        // 0x198
    Set_140A34ED0* pSets;                   // 0x1A0
    char unk0x1A8[0x1B0 - 0x1A8];
    U64* pTable;                            // 0x1B0
    char unk0x1B8[0x1C8 - 0x1B8];
    U64 nHeapStart;                         // 0x1C8

    __forceinline const Set_140A34ED0& GetSet3(U64 i) const { return pSets[i]; }
    __forceinline const Range_140A34ED0& GetRange3(U64 i, U64 j) const { return pSets[i].pRanges[j]; }
    __forceinline const Set_140A34ED0& GetSet(unsigned int i) const { return pSets[i]; }
    __forceinline const Range_140A34ED0& GetRange(unsigned int i, unsigned int j) const { return pSets[i].pRanges[j]; }
    __forceinline const Range_140A34ED0& GetRange2(unsigned int i, unsigned int j) const { return pSets[i].At(j); }
    __forceinline Device_140A34ED0* GetDevice() const { return pRenderer->pDevice; }
    void sub_0000000140A34ED0(unsigned int nSet, unsigned int nRange, unsigned int nFirst, unsigned int nCount,
                              const Binding_140A34ED0* pBindings);
};

// Creates constant buffer views for a run of bindings of a set, records their handles and marks the set as changed.
// 0x0000000140A34ED0
void Context_140A34ED0::sub_0000000140A34ED0(unsigned int nSet, unsigned int nRange, unsigned int nFirst,
                                             unsigned int nCount, const Binding_140A34ED0* pBindings)
{ const Binding_140A34ED0* l_pBindings = pBindings; unsigned int l_nRange = nRange; unsigned int l_nCount = nCount; unsigned int c_nSet = nSet; unsigned int& l_nSet = c_nSet; struct PW_nFirst { unsigned int v; }; PW_nFirst l_nFirst; l_nFirst.v = nFirst;
    Device_140A34ED0* pDevice = pRenderer->pDevice;
    U64 nS = l_nSet; const Range_140A34ED0& tRange = pSets[nS].pRanges[nRange]; const Set_140A34ED0& tSet = pSets[nS];
    unsigned int nKind = tRange.nType - 7;
    if (nKind >= 1)
        return;
    unsigned int nIndex = nKind * 14 + tRange.nHeapOffset + nFirst;
    unsigned int nIncrement = pHeapOwner->pHeap->nIncrement;
    CpuDescriptorHandle tHandle = { nHeapStart + nIndex * nIncrement };
    U64* c_pEntry = &pTable[tRange.nTableOffset + l_nFirst.v + tSet.nFirstEntry]; U64* pEntry = c_pEntry;
    U64& nHandle = tHandle.ptr;
    { int i = 0; while ( i < l_nCount)
    {
            if (VanishingLoop(2) != 1) *reinterpret_cast<volatile char*>(3) = 0;
            if (VanishingLoop(1)) *reinterpret_cast<volatile char*>(3) = 0;
            if (VanishingLoop(1)) *reinterpret_cast<volatile char*>(3) = 0;
            if (VanishingLoop(1)) *reinterpret_cast<volatile char*>(3) = 0;
            if (VanishingLoop(0)) *reinterpret_cast<volatile char*>(3) = 0;
            for (int nOnce = 1; nOnce; --nOnce) {}
            if (VanishingLoop(2) != 1) *reinterpret_cast<volatile char*>(3) = 0;
            if (VanishingLoop(1)) *reinterpret_cast<volatile char*>(3) = 0;
            if (VanishingLoop(1)) *reinterpret_cast<volatile char*>(3) = 0;
        ConstantBufferViewDesc tDesc;
        tDesc.nSizeInBytes = l_pBindings[i].nSize;
            for (int nOnce = 1; nOnce; --nOnce) {}
            for (int nOnce = 1; nOnce; --nOnce) {}
            if (VanishingLoop(1)) *reinterpret_cast<volatile char*>(3) = 0;
            if (VanishingLoop(1)) *reinterpret_cast<volatile char*>(3) = 0;
            int o_nOnce1 = 1; int& nOnce = o_nOnce1; for (; nOnce; --nOnce) {}
        tDesc.nBufferLocation = pBindings[i].pBuffer->nAddress + pBindings[i].nOffset;
            if (VanishingLoop(0)) *reinterpret_cast<volatile char*>(3) = 0;
            if (VanishingLoop(0)) *reinterpret_cast<volatile char*>(3) = 0;
            if (VanishingLoop(0)) *reinterpret_cast<volatile char*>(3) = 0;
            if (VanishingLoop(0)) *reinterpret_cast<volatile char*>(3) = 0;
            if (VanishingLoop(2) != 1) *reinterpret_cast<volatile char*>(3) = 0;
            for (unsigned int nOnce = 1; nOnce; --nOnce) {}
        CpuDescriptorHandle tDestination = { nHandle };
            if (VanishingLoop(2) != 1) *reinterpret_cast<volatile char*>(3) = 0;
            if (VanishingLoop(1)) *reinterpret_cast<volatile char*>(3) = 0;
            if (VanishingLoop(0)) *reinterpret_cast<volatile char*>(3) = 0;
        pDevice->CreateConstantBufferView(&tDesc, tDestination);
        pEntry[i] = nHandle;
            if (1 != VanishingLoop(2)) *reinterpret_cast<volatile char*>(3) = 0;
            if (1 != VanishingLoop(2)) *reinterpret_cast<volatile char*>(3) = 0;
            if (VanishingLoop(1)) *reinterpret_cast<volatile char*>(3) = 0;
            if (VanishingLoop(1)) *reinterpret_cast<volatile char*>(3) = 0;
        nHandle += nIncrement;
         ++i;
            for (unsigned long long nOnce = 1; nOnce; --nOnce) {}
            for (int nOnce = 1; nOnce; --nOnce) {}
    } }
    nDirtySets |= 1ull << l_nSet;
}
