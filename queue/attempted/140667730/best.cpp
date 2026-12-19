struct Object_1406683D0
{
    virtual void Destroy(unsigned int nFlags);
};

struct OwnedVector_140668310
{
    Object_1406683D0** pData;               // 0x00
    unsigned long long nSize;               // 0x08
};

Object_1406683D0** sub_0000000140668310(OwnedVector_140668310* pVector, Object_1406683D0** ppWhere);   // 0x0000000140668310

struct Named_140667730 : Object_1406683D0
{
    const unsigned char* pName;             // 0x08
};

inline bool NamesEqual_140667730(const unsigned char* pA, const unsigned char* pB)
{
    int nA = *pA++;
    int nB = *pB++;
    for (; nA != 0; nA = *pA++, nB = *pB++)
    {
        if (nA != nB)
            return false;
    }
    return nA == nB;
}

struct Registry_140667730
{
    char pad0[0x58];
    OwnedVector_140668310 tItems;           // 0x58
};

// Removes the first item whose name matches the item at nIndex (deleting it); false for a bad or empty index.
// 0x0000000140667730
bool sub_0000000140667730(Registry_140667730* pThis, int nIndex)
{
    if (nIndex < 0 || (unsigned int)nIndex >= pThis->tItems.nSize)
        return false;
    Named_140667730* pTarget = static_cast<Named_140667730*>(pThis->tItems.pData[nIndex]);
    if (!pTarget)
        return false;
    Object_1406683D0** ppEnd = pThis->tItems.pData + pThis->tItems.nSize;
    for (Object_1406683D0** pp = pThis->tItems.pData; pp != ppEnd; ++pp)
    {
        if (NamesEqual_140667730(static_cast<Named_140667730*>(*pp)->pName, pTarget->pName))
        {
            sub_0000000140668310(&pThis->tItems, pp);
            return true;
        }
    }
    return false;
}
