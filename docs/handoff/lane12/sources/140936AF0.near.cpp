struct Entry_1408C5280
{
    int nFirst;
    int nSecond;
    int nThird;
};

struct List_1408C5280
{
    char pad0[0x20];
    Entry_1408C5280* pEntries;   // 0x20
    unsigned int nCount;         // 0x28
};

struct Compare_1408C5280
{
    bool Equal(void* pUnused, const List_1408C5280* pLeft, const List_1408C5280* pRight);
};

// 0x00000001408C5280
bool Compare_1408C5280::Equal(void* pUnused, const List_1408C5280* pLeft, const List_1408C5280* pRight_p)
{
    const List_1408C5280* pRight = pRight_p;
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
