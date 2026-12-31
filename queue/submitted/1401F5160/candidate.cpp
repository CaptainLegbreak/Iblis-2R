// Storm's intrusive list link. The second word is the next object, or marks the end of the list with its lowest bit or as zero.
struct Link_1401F5700
{
    Link_1401F5700* pPrevLink;                  // 0x00
    unsigned long long nNext;                   // 0x08

    int IsEnd() const
    {
        int bEnd;
        if ((static_cast<long long>(nNext) & 1) || !nNext)
            bEnd = 1;
        else
            bEnd = 0;
        return bEnd;
    }
    void* Next() const
    {
        if (IsEnd())
            return nullptr;
        return reinterpret_cast<void*>(nNext);
    }
};

struct List_1401F5700
{
    int nLinkOffset;                            // 0x00
    Link_1401F5700 tEnd;                        // 0x08
};

// The first element of the list, or null when it is empty.
// 0x00000001401F5160
void* sub_00000001401F5160(List_1401F5700* pList)
{
    return pList->tEnd.Next();
}
