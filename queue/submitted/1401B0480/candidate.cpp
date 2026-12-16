// Erases one entry of the global table: moves the later entries down one, destroys the last and shrinks the count.
struct Element_1415B18B0
{
    unsigned long long nKey;   // 0x00
    char aData[0x20];          // 0x08
};

struct Array_1415B18B0
{
    Element_1415B18B0* pData;     // 0x00
    unsigned long long nCount;    // 0x08
    long long nCapacity;          // 0x10
};

extern Array_1415B18B0 g_0000000141E149F0;   // 0x0000000141E149F0

Element_1415B18B0* sub_00000001401B26C0(Element_1415B18B0* pThis, Element_1415B18B0* pOther);   // 0x00000001401B26C0
// iblis: differs same 0x28-byte table element, named after the global table's declaration
void sub_00000001401B1C30(Element_1415B18B0* pFirst, Element_1415B18B0* pLast);   // 0x00000001401B1C30
// iblis: differs same 0x28-byte table element, named after the global table's declaration

// 0x00000001401B0480
Element_1415B18B0* sub_00000001401B0480(void* pUnused, Element_1415B18B0* pWhere)
{
    Element_1415B18B0* pDest = pWhere;
    Element_1415B18B0* pLast = g_0000000141E149F0.pData + g_0000000141E149F0.nCount;
    for (Element_1415B18B0* pSource = pWhere + 1; pSource != pLast; ++pDest, ++pSource)
        sub_00000001401B26C0(pDest, pSource);
    sub_00000001401B1C30(pDest, g_0000000141E149F0.pData + g_0000000141E149F0.nCount);
    --g_0000000141E149F0.nCount;
    return pWhere;
}
