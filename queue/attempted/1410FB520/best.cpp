struct Element_1410FB520
{
    char aData[0x28];               // 0x00
};

struct Span_1410FB520
{
    Element_1410FB520* pData;       // 0x00
    unsigned long long nCount;      // 0x08
};

struct Tag_1410FB520
{
};

class List_1410FB520
{
public:
    void Construct(Element_1410FB520* pFirst, Element_1410FB520* pLast, Tag_1410FB520 tag);   // 0x00000001406818C0
    Element_1410FB520* pFirst = nullptr;    // 0x00
    Element_1410FB520* pLast = nullptr;     // 0x08
    Element_1410FB520* pEnd = nullptr;      // 0x10
};

inline List_1410FB520 MakeList_1410FB520(const Span_1410FB520* pSpan)
{
    List_1410FB520 list;
    list.Construct(pSpan->pData, pSpan->pData + pSpan->nCount, Tag_1410FB520());
    return list;
}

void sub_00000001410FB060(void* pTable, int nId, Tag_1410FB520 tag, List_1410FB520 list);   // 0x00000001410FB060

struct Owner_1410FB520
{
    char pad_0000[0x8];             // 0x00
    char aTable[0x8];               // 0x08
};

// 0x00000001410FB520
void sub_00000001410FB520(Owner_1410FB520* pOwner, int* pId, void* pUnused, const Span_1410FB520* pSpan)
{
    sub_00000001410FB060(pOwner->aTable, *pId, Tag_1410FB520(), MakeList_1410FB520(pSpan));
}
