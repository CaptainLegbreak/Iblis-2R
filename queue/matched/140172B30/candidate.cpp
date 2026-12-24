// Erases one entry of the global table: moves the later entries down one, destroys the last and shrinks the count.
struct Element_141523130
{
    unsigned long long nKey;   // 0x00
    char aData[0x20];          // 0x08
};

struct Array_141523130
{
    Element_141523130* pData;     // 0x00
    unsigned long long nCount;    // 0x08
    long long nCapacity;          // 0x10
};

extern Array_141523130 g_0000000141D25770;   // 0x0000000141D25770

Element_141523130* sub_0000000140174D70(Element_141523130* pThis, Element_141523130* pOther);   // 0x0000000140174D70
// iblis: differs same 0x28-byte table element, named after the global table's declaration
void sub_00000001401742E0(Element_141523130* pFirst, Element_141523130* pLast);   // 0x00000001401742E0
// iblis: differs same 0x28-byte table element, named after the global table's declaration

// 0x0000000140172B30
Element_141523130* sub_0000000140172B30(void* pUnused, Element_141523130* pWhere)
{
    Element_141523130* pDest = pWhere;
    Element_141523130* pLast = g_0000000141D25770.pData + g_0000000141D25770.nCount;
    for (Element_141523130* pSource = pWhere + 1; pSource != pLast; ++pDest, ++pSource)
        sub_0000000140174D70(pDest, pSource);
    sub_00000001401742E0(pDest, g_0000000141D25770.pData + g_0000000141D25770.nCount);
    --g_0000000141D25770.nCount;
    return pWhere;
}
