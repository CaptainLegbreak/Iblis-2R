// iblis: eh:sc
// Ends a reader and gives its memory back.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Reset(void* pMemory);
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Reader_140AA9AD0
{
    IAllocator* pAllocator;                 // 0x00
    char unk0x08[0x70];
    void* pData;                            // 0x78
    char unk0x80[4];
    int nSize;                              // 0x84
    char unk0x88[0xC];
    int n94;                                // 0x94
};
void sub_0000000140B4D8E0(Reader_140AA9AD0* pReader);   // 0x0000000140B4D8E0
// iblis: differs this unit's own view of the types; same registers and sizes

// 0x0000000140AA9AD0
void sub_0000000140AA9AD0(Reader_140AA9AD0* pReader) noexcept
{
    pReader->n94 = 0;
    sub_0000000140B4D8E0(pReader);
    if (pReader->pData)
    {
        pReader->pAllocator->Free(pReader->pData);
        pReader->pData = nullptr;
    }
    pReader->nSize = 0;
}
