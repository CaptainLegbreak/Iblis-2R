struct Element_14092A140
{
    char pad0x00[0x88];
};

struct Array_14092A140
{
    Element_14092A140* pData;               // 0x00
    unsigned long long nCount;              // 0x08
};

struct Owner_99CB80
{
    void sub_0000000140929F40(void*context);   // 0x0000000140929F40
};
struct Object_88BA30;
Object_88BA30*sub_000000014081A630(Object_88BA30*p,unsigned int flags);   // 0x000000014081A630

inline Element_14092A140* begin(Array_14092A140& tArray) { return tArray.pData; }
inline Element_14092A140* end(Array_14092A140& tArray) { return tArray.pData + tArray.nCount; }

// Hands every element to 0x140929F40 with pList, then destroys them all and empties the array.
// 0x000000014092A140
void sub_000000014092A140(Array_14092A140* pArray, void* pList)
{
    for (Element_14092A140& tElement : *pArray)
        ((Owner_99CB80*)(&tElement))->sub_0000000140929F40(pList);

    for (Element_14092A140& tElement : *pArray)
        sub_000000014081A630((Object_88BA30*)&tElement, 0);

    pArray->nCount = 0;
}
