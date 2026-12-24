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
bool sub_00000001409ADF90(Arena* self, unsigned index, Slice* first, Slice* second, void* context);   // 0x00000001409ADF90
extern char g_0000000141677E48[];   // 0x0000000141677E48

// One ring of streamed pages: the page's two slices, the arena it comes from, its size and how much is used.
struct Ring_1409C7510
{
    Slice tFirst;                           // 0x00
    Slice tSecond;                          // 0x10
    Arena* pArena;                          // 0x20
    unsigned nCapacity;                     // 0x28
    unsigned nUsed;                         // 0x2C

    __forceinline bool Fits(unsigned nCount)
    {
        if (!tFirst.entry && !sub_00000001409ADF90(pArena, nCapacity, &tFirst, &tSecond, g_0000000141677E48))
            return false;
        return nUsed + nCount <= nCapacity;
    }
};

struct Desc_1409C7510
{
    unsigned char nUnk0;
    unsigned char nKind;                    // 0x01
};
struct Block_1409C7510
{
    Desc_1409C7510* pDesc;                  // 0x00
    char pad08[4];
    unsigned nSize;                         // 0x0C
    unsigned nSlot;                         // 0x10
    bool bPartial;                          // 0x14
    char pad15[3];
};
struct Range_1409C7510
{
    unsigned nFirst;                        // 0x00
    unsigned nCount;                        // 0x04
};

struct Context_1409C7510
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
struct Device_1409C7510
{
    char pad00[0x68];
    Context_1409C7510* pContext;            // 0x68
};

struct C_1409C799C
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

struct Frame_1409C7510
{
    char pad00[0x28];
    Device_1409C7510* pDevice;              // 0x28
    C_1409C799C* pOwner;                    // 0x30
};

template <void (C_1409C799C::*pfnSet)(unsigned, char*)>
inline void SetBlock_1409C7510(C_1409C799C* pOwner, unsigned nIndex, char* pData)
{
    (pOwner->*pfnSet)(nIndex, pData);
}

struct Blocks_1409C7510
{
    char pad00[0x20];
    Ring_1409C7510* pRingA;                 // 0x20
    Ring_1409C7510* pRingB;                 // 0x28
    Block_1409C7510* aBlocks;               // 0x30
    char pad38[8];
    void** aSources;                        // 0x40
    char pad48[0x20];
    Range_1409C7510* aRanges;               // 0x68

    void Upload(Frame_1409C7510* pFrame, unsigned nIndex);
};

// 0x00000001409C7510
void Blocks_1409C7510::Upload(Frame_1409C7510* pFrame, unsigned nIndex)
{
    Block_1409C7510* pBlock = &aBlocks[nIndex];
    Ring_1409C7510* pRing = pBlock->pDesc->nKind == 3 ? pRingA : pRingB;
    Arena* pArena = pRing->pArena;
    unsigned nSize = pBlock->nSize;
    unsigned nOffset = 0;
    if (pBlock->bPartial)
    {
        Range_1409C7510* pRange = &aRanges[nIndex];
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
    SetBlock_1409C7510<&C_1409C799C::SetBlock>(pFrame->pOwner, nIndex, pSecond);
}
