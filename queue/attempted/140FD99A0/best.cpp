extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct Block_140FD99A0
{
    void* pData;            // 0x00
    unsigned int nCount;    // 0x08
    unsigned int nStride;   // 0x0C
};

struct Reader_140FD99A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual bool Read(Block_140FD99A0 tBlock);   // +0x40
};

struct Source_140FD99A0
{
    virtual void Slot0();
    virtual Reader_140FD99A0* GetReader();   // +0x08
};

// Fills the block from the source's reader, or clears it (at least 4 bytes) when there is no reader or the read fails.
// 0x0000000140FD99A0
void sub_0000000140FD99A0(Block_140FD99A0* pBlock, Source_140FD99A0* pSource)
{
    Reader_140FD99A0* pReader = pSource->GetReader();
    unsigned int nCount = pBlock->nCount;
    if (pReader)
    {
        Block_140FD99A0 tBlock = { pBlock->pData, nCount, pBlock->nStride };
        if (pReader->Read(tBlock))
            return;
    }
    unsigned int nSize = nCount * pBlock->nStride;
    memset(pBlock->pData, 0, nSize > 4 ? nSize : 4);
}
