struct Pool_140178810;
void sub_0000000140178810(Pool_140178810* pPool);   // 0x0000000140178810

struct Cursor_1401781F0
{
    unsigned int* pBegin;                   // 0x00
    unsigned int* pEnd;                     // 0x08
    __forceinline void Pop() { --pEnd; }
};

struct Pool_1401781F0
{
    virtual void Slot0();
    virtual void OnRemoved();               // 0x08

    unsigned int** ppBlocks;                // 0x08 (positions, 256 to a block)
    unsigned int** ppBlocksEnd;             // 0x10
    unsigned int** ppBlocksCapacity;        // 0x18
    Cursor_1401781F0 tCursor;               // 0x20 (packed handles)

    __forceinline unsigned int& Position(unsigned int nHandle) { return ppBlocks[(nHandle >> 8) & 0xFFF][nHandle & 0xFF]; }
};

// Removes a range of handles from the sparse set, filling each hole with the last one; removing them all clears it.
// 0x00000001401781F0
void sub_00000001401781F0(Pool_1401781F0* pPool, const unsigned int* pFirst, const unsigned int* pLast)
{
    if (pLast - pFirst == pPool->tCursor.pEnd - pPool->tCursor.pBegin)
    {
        sub_0000000140178810((Pool_140178810*)pPool);
        return;
    }
    for (; pFirst != pLast; ++pFirst)
    {
        unsigned int& nSlot = pPool->Position(*pFirst);
        unsigned int nPosition = nSlot;
        unsigned int nMoved = pPool->tCursor.pEnd[-1];
        pPool->Position(nMoved) = nPosition;
        pPool->tCursor.pBegin[nPosition] = nMoved;
        nSlot = 0xFFFFF;
        pPool->tCursor.Pop();
        pPool->OnRemoved();
    }
}
