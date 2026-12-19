struct Entry_140F07C20
{
    void* aValues[3];               // 0x00
};

struct EntryArray_140F07C20
{
    Entry_140F07C20* pData;         // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C

    bool sub_00000001407EFEA0(unsigned int nCapacity);   // 0x00000001407EFEA0
};

struct Vec3_140F07C20
{
    float x, y, z;
};

struct Node_140F07C20
{
    unsigned int nFlags;            // 0x00
    char aUnknown04[0x64];          // 0x04
    Vec3_140F07C20 tVec68;          // 0x68 (flag 1)
    Vec3_140F07C20 tVec74;          // 0x74 (flag 2)
    Vec3_140F07C20 tVec80;          // 0x80 (flag 4)
    char aUnknown8C[4];             // 0x8C
    EntryArray_140F07C20 tEntries;  // 0x90
};

void sub_00000001407EED70(Node_140F07C20* pThis, Node_140F07C20* pOther);   // 0x00000001407EED70

static inline void MergeEntries_140F07C20(EntryArray_140F07C20* pDest, EntryArray_140F07C20* pFrom)
{
    if (pDest->nSize < pFrom->nSize)
    {
        Entry_140F07C20* pData = pDest->pData;
        pDest->pData = pFrom->pData;
        pFrom->pData = pData;
        unsigned int nSize = pDest->nSize;
        pDest->nSize = pFrom->nSize;
        pFrom->nSize = nSize;
        unsigned int nCapacity = pDest->nCapacity;
        pDest->nCapacity = pFrom->nCapacity;
        pFrom->nCapacity = nCapacity;
    }
    if (pFrom->nSize)
    {
        unsigned int nNeeded = pDest->nSize + pFrom->nSize;
        if (nNeeded <= pDest->nCapacity || pDest->sub_00000001407EFEA0(nNeeded))
        {
            Entry_140F07C20* pSlot = pDest->pData + pDest->nSize;
            Entry_140F07C20* pEnd = pSlot + pFrom->nSize;
            const Entry_140F07C20* pSource = pFrom->pData;
            for (; pSlot < pEnd; ++pSlot, ++pSource)
            {
                if (pSlot)
                    *pSlot = *pSource;
            }
            pDest->nSize += pFrom->nSize;
        }
    }
}

// Moves the other node's entries onto this one (taking the larger list's storage), copies the vectors the other
// node's flags mark as set, then merges the rest.
// 0x0000000140F07C20
void sub_0000000140F07C20(Node_140F07C20* pThis, Node_140F07C20* pOther)
{
    MergeEntries_140F07C20(&pThis->tEntries, &pOther->tEntries);
    if (pOther->nFlags & 4)
        pThis->tVec80 = pOther->tVec80;
    if (pOther->nFlags & 1)
        pThis->tVec68 = pOther->tVec68;
    if (pOther->nFlags & 2)
        pThis->tVec74 = pOther->tVec74;
    sub_00000001407EED70(pThis, pOther);
}
