struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct BlockList_1401B6160
{
    void** pBegin;                          // 0x00
    void** pEnd;                            // 0x08
    void** pCapacity;                       // 0x10

    void Clear() { pEnd = pBegin; }
};

struct Cursor_1401B6160
{
    char* pBegin;                           // 0x00
    char* pCur;                             // 0x08

    void Rewind() { pCur = pBegin; }
};

struct Pool_1401B6160
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Reset();                   // 0x10

    BlockList_1401B6160 tBlocks;            // 0x08
    Cursor_1401B6160 tCursor;               // 0x20
};

// Frees every held block, empties the list, rewinds the buffer and resets.
// 0x00000001401B6160
void sub_00000001401B6160(Pool_1401B6160* pPool)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [&]() -> void
    {
        void** ppEnd = pPool->tBlocks.pEnd;
        for (void** ppBlock = pPool->tBlocks.pBegin; ppBlock != ppEnd; ++ppBlock)
        {
            void* pBlock = *ppBlock;
            if (pBlock)
                sub_00000001406DC3E0()->Free(pBlock);
        }
        pPool->tBlocks.Clear();
        pPool->tCursor.Rewind();
        pPool->Reset();
    }();
}
