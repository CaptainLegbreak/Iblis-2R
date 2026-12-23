// Uploads one constant block into the frame's ring of streamed pages: the whole block, or for a partly dirty block
// only its dirty range (or the range from its start) when that fits; takes the space from the ring (a page is
// fetched on demand, one retry), copies through the context and hands the CPU-side copy to the block's owner.
struct Entry { unsigned long long index; };
struct Slice { char* data; Entry* entry; };
struct Arena
{
    char prefix[0xB8];
    char* first;                            // 0xB8
    char* second;                           // 0xC0
    char gapC8[0x28];
    unsigned nFormat;                       // 0xF0
    char gapF4[4];
    unsigned stride;                        // 0xF8
};
bool sub_0000000140A20BA0(Arena* self, unsigned index, Slice* first, Slice* second, void* context);   // 0x0000000140A20BA0
extern char g_0000000141765050[];   // 0x0000000141765050

// One ring of streamed pages: the page's two slices, the arena it comes from, its size and how much is used.
struct Ring_140A3A440
{
    Slice tFirst;                           // 0x00
    Slice tSecond;                          // 0x10
    Arena* pArena;                          // 0x20
    unsigned nCapacity;                     // 0x28
    unsigned nUsed;                         // 0x2C

    __forceinline bool Fits(unsigned nCount)
    {
        if (!tFirst.entry && !sub_0000000140A20BA0(pArena, nCapacity, &tFirst, &tSecond, g_0000000141765050))
            return false;
        return nUsed + nCount <= nCapacity;
    }
};

struct Desc_140A3A440
{
    unsigned char nUnk0;
    unsigned char nKind;                    // 0x01
};
struct Block_140A3A440
{
    Desc_140A3A440* pDesc;                  // 0x00
    char pad08[4];
    unsigned nSize;                         // 0x0C
    unsigned nSlot;                         // 0x10
    bool bPartial;                          // 0x14
    char pad15[3];
};
struct Range_140A3A440
{
    unsigned nFirst;                        // 0x00
    unsigned nCount;                        // 0x04
};

struct Context_140A3A440
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Copy(int nCount, char** ppDest, unsigned* pnSize, unsigned nSize, void** ppSources, void* pReserved, unsigned nFormat);   // slot 23
};
struct Device_140A3A440
{
    char pad00[0x68];
    Context_140A3A440* pContext;            // 0x68
};

struct C_140A3A680
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void SetBlock(unsigned nIndex, char* pData);   // slot 32
};

struct Frame_140A3A440
{
    char pad00[0x28];
    Device_140A3A440* pDevice;              // 0x28
    C_140A3A680* pOwner;                    // 0x30
};

template <void (C_140A3A680::*pfnSet)(unsigned, char*)>
inline void SetBlock_140A3A440(C_140A3A680* pOwner, unsigned nIndex, char* pData)
{
    (pOwner->*pfnSet)(nIndex, pData);
}

struct Blocks_140A3A440
{
    char pad00[0x20];
    Ring_140A3A440* pRingA;                 // 0x20
    Ring_140A3A440* pRingB;                 // 0x28
    Block_140A3A440* aBlocks;               // 0x30
    char pad38[8];
    void** aSources;                        // 0x40
    char pad48[0x20];
    Range_140A3A440* aRanges;               // 0x68

    void Upload(Frame_140A3A440* pFrame, unsigned nIndex);
};

// 0x0000000140A3A440
void Blocks_140A3A440::Upload(Frame_140A3A440* pFrame, unsigned nIndex)
{
    Block_140A3A440* pBlock = &aBlocks[nIndex];
    Ring_140A3A440* pRing = pBlock->pDesc->nKind == 3 ? pRingA : pRingB;
    Arena* pArena = pRing->pArena;
    unsigned nSize = pBlock->nSize;
    unsigned nOffset = 0;
    if (pBlock->bPartial)
    {
        Range_140A3A440* pRange = &aRanges[nIndex];
        unsigned nCount = pRange->nCount;
        if (!nCount)
            return;
        if (pRing->Fits(nCount) && pRange->nFirst <= pRing->nUsed)
        {
            nSize = pRange->nCount;
            nOffset = pRange->nFirst;
        }
        else
        {
            nCount = pRange->nCount + pRange->nFirst;
            if (pRing->Fits(nCount))
            {
                nSize = pRange->nFirst;
                nOffset = pRing->nUsed;
                if (nSize < nOffset)
                    nOffset = nSize;
                nSize -= nOffset;
                nSize += pRange->nCount;
            }
        }
    }
    int nTries = 0;
    while (!pRing->Fits(nSize))
    {
        if (nTries)
            return;
        nTries = 1;
    }
    unsigned nUsed = pRing->nUsed;
    unsigned nBytes = nUsed * pRing->pArena->stride;
    char* pSecond = pRing->tSecond.data;
    pRing->nUsed = nUsed + nSize;
    char* pDest = pRing->tFirst.data + nBytes;
    unsigned nCopied = nSize;
    pSecond = pSecond + nBytes - nOffset * pArena->stride;
    pFrame->pDevice->pContext->Copy(1, &pDest, &nCopied, nSize, &aSources[pBlock->nSlot + nOffset], nullptr, pArena->nFormat);
    SetBlock_140A3A440<&C_140A3A680::SetBlock>(pFrame->pOwner, nIndex, pSecond);
}
