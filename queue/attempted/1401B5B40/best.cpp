struct SparseSet_1405F7A50;
void sub_00000001401B6160(SparseSet_1405F7A50* pPool);   // 0x00000001401B6160

struct Cursor_1401B5B40
{
    unsigned int* pBegin;                   // 0x00
    unsigned int* pEnd;                     // 0x08
    __forceinline void Pop() { --pEnd; }
};

struct Pool_1401B5B40
{
    virtual void Slot0();
    virtual void OnRemoved();               // 0x08

    unsigned int** ppBlocks;                // 0x08 (positions, 256 to a block)
    unsigned int** ppBlocksEnd;             // 0x10
    unsigned int** ppBlocksCapacity;        // 0x18
    Cursor_1401B5B40 tCursor;               // 0x20 (packed handles)

    __forceinline unsigned int& Position(unsigned int nHandle) { return ppBlocks[(nHandle >> 8) & 0xFFF][nHandle & 0xFF]; }
};

// Removes a range of handles from the sparse set, filling each hole with the last one; removing them all clears it.
// 0x00000001401B5B40
void sub_00000001401B5B40(Pool_1401B5B40* pPool, const unsigned int* pFirst, const unsigned int* pLast)
{
    if (pLast - pFirst == pPool->tCursor.pEnd - pPool->tCursor.pBegin)
    {
        sub_00000001401B6160((SparseSet_1405F7A50*)pPool);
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
