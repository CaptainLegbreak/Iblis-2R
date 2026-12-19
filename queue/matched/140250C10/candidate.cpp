struct Entry_140250C10
{
    int nKey;                               // 0x00
    int nValue;                             // 0x04
};

struct Table_140250C10
{
    Entry_140250C10* pEntries;              // 0x00
    unsigned long long nCount;              // 0x08
};

inline Entry_140250C10* LowerBound_140250C10(Entry_140250C10* pFirst, Entry_140250C10* pLast, int nKey)
{
    while (pFirst != pLast)
    {
        Entry_140250C10* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}

// Non-original index-return lookup boundary models the observed signed-index result check.
inline int FindIndex(Table_140250C10* table,int key) {
 auto* first=LowerBound_140250C10(table->pEntries,table->pEntries+table->nCount,key);
 if(first!=table->pEntries+table->nCount && first->nKey==key)return (int)(first-table->pEntries);
 return -1;
}
// 0x0000000140250C10
Entry_140250C10* sub_0000000140250C10(Table_140250C10* table,int key) {
 int i=FindIndex(table,key);
 return i>=0?table->pEntries+i:nullptr;
}
