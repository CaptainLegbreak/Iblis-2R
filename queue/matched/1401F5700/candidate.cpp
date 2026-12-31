// Storm's intrusive list link. The second word is the next link itself when its lowest bit is set (the list's own end) or it is zero,
// and else the next object, which holds its link as far in as this link's object does.
struct Link_1401F5700
{
    Link_1401F5700* pPrevLink;                  // 0x00
    unsigned long long nNext;                   // 0x08

    Link_1401F5700* NextLink()
    {
        if ((nNext & 1) == 0 && nNext != 0)
        {
            int nOffset = static_cast<int>(reinterpret_cast<unsigned long long>(this)) - static_cast<int>(pPrevLink->nNext);
            return reinterpret_cast<Link_1401F5700*>(nNext + nOffset);
        }
        return reinterpret_cast<Link_1401F5700*>(nNext & ~1ULL);
    }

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

    void Unlink()
    {
        if (pPrevLink != nullptr)
        {
            NextLink()->pPrevLink = pPrevLink;
            pPrevLink->nNext = nNext;
            pPrevLink = nullptr;
            nNext = 0;
        }
    }
};

struct List_1401F5700
{
    int nLinkOffset;                            // 0x00
    Link_1401F5700 tEnd;                        // 0x08
};

// The first element of the list, or null when it is empty. The loop below keeps its values in registers that this function leaves alone.
// 0x00000001401F5160
static __declspec(noinline) void* sub_00000001401F5160(List_1401F5700* pList)
{
    return pList->tEnd.Next();
}

// Takes every element out of the list.
// 0x00000001401F5700
void sub_00000001401F5700(List_1401F5700* pList)
{
    while (void* pElement = sub_00000001401F5160(pList))
        reinterpret_cast<Link_1401F5700*>(static_cast<char*>(pElement) + pList->nLinkOffset)->Unlink();
}
