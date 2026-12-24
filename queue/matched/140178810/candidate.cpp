struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct BlockList_140178810
{
    void** pBegin;                          // 0x00
    void** pEnd;                            // 0x08
    void** pCapacity;                       // 0x10

    void Clear() { pEnd = pBegin; }
};

struct Cursor_140178810
{
    char* pBegin;                           // 0x00
    char* pCur;                             // 0x08

    void Rewind() { pCur = pBegin; }
};

struct Pool_140178810
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Reset();                   // 0x10

    BlockList_140178810 tBlocks;            // 0x08
    Cursor_140178810 tCursor;               // 0x20
};

// Frees every held block, empties the list, rewinds the buffer and resets.
// 0x0000000140178810
void sub_0000000140178810(Pool_140178810* pPool)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [&]() -> void
    {
        void** ppEnd = pPool->tBlocks.pEnd;
        for (void** ppBlock = pPool->tBlocks.pBegin; ppBlock != ppEnd; ++ppBlock)
        {
            void* pBlock = *ppBlock;
            if (pBlock)
                sub_000000014066C7B0()->Free(pBlock);
        }
        pPool->tBlocks.Clear();
        pPool->tCursor.Rewind();
        pPool->Reset();
    }();
}
