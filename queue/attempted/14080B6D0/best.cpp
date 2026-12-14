extern int g_0000000141D38140;   // 0x0000000141D38140

struct Entry_14080B6D0
{
    void* pValue;       // 0x00
    char tKey[0x08];    // 0x08
};

struct List_14080B6D0
{
    Entry_14080B6D0* pData;     // 0x00
    unsigned int nCount;        // 0x08
};

struct Object_14080B6D0
{
    void* p00;          // 0x00
    void* pTarget;      // 0x08
};

bool sub_00000001407FCAD0(void* pKey, const void* pName);   // 0x00000001407FCAD0
void sub_0000000140817440(void* pValue, void* pTarget);   // 0x0000000140817440

inline unsigned int Find_14080B6D0(const List_14080B6D0* pList, const void* pName)
{
    for (unsigned int i = 0; i < pList->nCount; ++i)
    {
        if (sub_00000001407FCAD0(pList->pData[i].tKey, pName))
            return i;
    }
    return (unsigned int)g_0000000141D38140;
}

// Looks the name up in the list; when found, hands the entry's value to 0x140817440 with this object's target and
// reports success.
// 0x000000014080B6D0
bool sub_000000014080B6D0(Object_14080B6D0* pThis, const void* pName, const List_14080B6D0* pList)
{
    unsigned int nIndex = Find_14080B6D0(pList, pName);
    if (nIndex == (unsigned int)g_0000000141D38140)
        return false;
    sub_0000000140817440(pList->pData[nIndex].pValue, pThis->pTarget);
    return true;
}
