struct Entry_140936AF0
{
    int nFirst;
    int nSecond;
    int nThird;
};

struct List_140936AF0
{
    char pad0[0x20];
    Entry_140936AF0* pEntries;   // 0x20
    unsigned int nCount;         // 0x28
};

struct Compare_140936AF0
{
    bool Equal(void* pUnused, const List_140936AF0* pLeft, const List_140936AF0* pRight);
};

// 0x0000000140936AF0
bool Compare_140936AF0::Equal(void* pUnused, const List_140936AF0* pLeft, const List_140936AF0* pRight_p)
{
    const List_140936AF0* pRight = pRight_p;
    unsigned int nCount = pLeft->nCount;
    if (nCount == pRight->nCount)
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            if (pRight->pEntries[i].nThird != pLeft->pEntries[i].nThird)
                return false;
            if (pLeft->pEntries[i].nFirst != pRight->pEntries[i].nFirst)
                return false;
        }
        return true;
    }
    return false;
}
