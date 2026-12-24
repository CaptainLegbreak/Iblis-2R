struct Item_1409EE3B0
{
    unsigned short n00;                 // 0x00
    unsigned short nCode;               // 0x02: low byte the variant, high byte the kind
};

// Maps an item's kind (and, for kind 1, its variant) to a category; 0 for kinds it does not know.
// 0x00000001409EE3B0
static __declspec(noinline) unsigned char sub_00000001409EE3B0(const Item_1409EE3B0* pItem)
{
    unsigned int nCode = pItem->nCode;
    unsigned int nVariantLocal = nCode & 0xFF;
    unsigned int& nVariant = nVariantLocal;
    unsigned int nKind = nCode & 0xFF00;
    switch (nKind)
    {
    case 0x100:
        switch (nVariant)
        {
        case 0x50:
        case 0x55:
        case 0x57:
        case 0x60:
            return 2;
        }
        return 1;
    case 0x400:
    case 0xA00:
    case 0xC00:
    case 0xD00:
        return 3;
    case 0xF00:
        return 2;
    case 0x900:
    case 0x1900:
        return 7;
    case 0xB00:
    case 0x1600:
        return 5;
    case 0x2200:
        return 4;
    case 0x3100:
        return 6;
    case 0x3E00:
    case 0x5900:
        return 8;
    case 0x5A00:
        return 9;
    case 0x8A00:
        return 10;
    }
    return 0;
}

struct Info_1409EDAB0;
void sub_00000001409EDFC0(unsigned char* pCategory, void* pFirst, void* pSecond);   // 0x00000001409EDFC0

struct Context_1409EDAB0
{
    char unk00[0x08];
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10
};

struct Entry_1409EDAB0
{
    char unk00[0x02];
    Item_1409EE3B0 tItem;                   // 0x02
    char unk06[0x78 - 0x06];
    unsigned char nCategory;                // 0x78
};

// Stores the entry's item category, then fills in the rest from the context's two sources.
// 0x00000001409EDAB0
void sub_00000001409EDAB0(Context_1409EDAB0* pContext, Entry_1409EDAB0* pEntry)
{
    unsigned char* pCategory = &pEntry->nCategory;
    *pCategory = sub_00000001409EE3B0(&pEntry->tItem);
    sub_00000001409EDFC0(pCategory, pContext->pFirst, pContext->pSecond);
}
