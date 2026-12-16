struct Element_14099CD80
{
    char pad0x00[0x88];
};

struct Array_14099CD80
{
    Element_14099CD80* pData;               // 0x00
    unsigned long long nCount;              // 0x08
};

void sub_000000014099CB80(void* pObject, void* pList);   // 0x000000014099CB80
void sub_000000014088BA30(void* pObj, int nFlags);   // 0x000000014088BA30

inline Element_14099CD80* begin(Array_14099CD80& tArray) { return tArray.pData; }
inline Element_14099CD80* end(Array_14099CD80& tArray) { return tArray.pData + tArray.nCount; }

// Hands every element to 0x14099CB80 with pList, then destroys them all and empties the array.
// 0x000000014099CD80
void sub_000000014099CD80(Array_14099CD80* pArray, void* pList)
{
    for (Element_14099CD80& tElement : *pArray)
        sub_000000014099CB80(&tElement, pList);

    for (Element_14099CD80& tElement : *pArray)
        sub_000000014088BA30(&tElement, 0);

    pArray->nCount = 0;
}
