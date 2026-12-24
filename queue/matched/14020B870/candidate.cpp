struct Entry_14020B870
{
    int nKey;                               // 0x00
    int nValue;                             // 0x04
};

struct Table_14020B870
{
    Entry_14020B870* pEntries;              // 0x00
    unsigned long long nCount;              // 0x08
};

inline Entry_14020B870* LowerBound_14020B870(Entry_14020B870* pFirst, Entry_14020B870* pLast, int nKey)
{
    while (pFirst != pLast)
    {
        Entry_14020B870* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}

// Non-original index-return lookup boundary models the observed signed-index result check.
inline int FindIndex(Table_14020B870* table,int key) {
 auto* first=LowerBound_14020B870(table->pEntries,table->pEntries+table->nCount,key);
 if(first!=table->pEntries+table->nCount && first->nKey==key)return (int)(first-table->pEntries);
 return -1;
}
// 0x000000014020B870
Entry_14020B870* sub_000000014020B870(Table_14020B870* table,int key) {
 int i=FindIndex(table,key);
 return i>=0?table->pEntries+i:nullptr;
}
