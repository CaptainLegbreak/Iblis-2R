struct NameId_1407E9270
{
    int nId;                                // 0x00
};
// A shared text.
struct SharedText_1407E9270
{
    char aUnk00[0x10];
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aUnk14[0xC];                       // 0x14
    union                                   // 0x20
    {
        const char* pFar;
        char aNear[1];
    };
};
struct Text_1407E9270
{
    SharedText_1407E9270* p;                // 0x00

    __forceinline unsigned int Length() const { return p ? p->nLength & 0x3FFFFFFF : 0; }
    __forceinline const char* Data() const
    {
        const char* x = nullptr;
        if (p)
        {
            x = p->aNear;
            if (p->nLength < 0)
                x = *(const char* const*)x;
        }
        return x;
    }
    __forceinline NameId_1407E9270 Id() const;
    __forceinline NameId_1407E9270 Id2() const;
};
struct Item_1407E9270
{
    NameId_1407E9270 tName;                 // 0x00
    char aUnk04[0x10];
};
struct Array_1407E47E0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
struct Floats_1407E9270
{
    unsigned int* pData;                    // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
struct Texts_1407E9270
{
    Text_1407E9270* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
void sub_00000001407E6720(NameId_1407E9270* pId, const char* pText, int nLength);   // 0x00000001407E6720
// iblis: differs here the result is a 4-byte name id, not a string
bool sub_00000001407E9980(Array_1407E47E0* p, unsigned int n);   // 0x00000001407E9980

struct Object_1407E9270
{
    char aUnk00[0x14];
    unsigned short nFlags;                  // 0x14
    char aUnk16[0x6A];
    Floats_1407E9270 tItemData;             // 0x80: items of 20 bytes, counted in words
    Texts_1407E9270 tItemNames;             // 0x90
    Texts_1407E9270 tNames;                 // 0xA0
    Array_1407E47E0 tIds;                   // 0xB0
};

__forceinline NameId_1407E9270 Text_1407E9270::Id() const
{
    int n;
    const char* s;
    if (p)
    {
        n = p->nLength & 0x3FFFFFFF;
        s = p->aNear;
        if (p->nLength < 0)
            s = *(const char* const*)s;
    }
    else
    {
        n = 0;
        s = nullptr;
    }
    NameId_1407E9270 t;
    sub_00000001407E6720(&t, s, n);
    return t;
}
__forceinline NameId_1407E9270 Text_1407E9270::Id2() const
{
    int n = p ? p->nLength & 0x3FFFFFFF : 0;
    const char* s = nullptr;
    if (p)
    {
        const char* q = p->aNear;
        if (p->nLength < 0)
            q = *(const char* const*)q;
        s = q;
    }
    NameId_1407E9270 t;
    sub_00000001407E6720(&t, s, n);
    return t;
}

// Makes the name ids of the object's items and names from their texts. False when there is no room for the ids.
// 0x00000001407E9270
bool sub_00000001407E9270(Object_1407E9270* pThis)
{
    pThis->nFlags &= ~8;
    Item_1407E9270* pItem = (Item_1407E9270*)pThis->tItemData.pData;
    const unsigned int nItems = (unsigned int)((unsigned long long)pThis->tItemData.nSize * 4 / sizeof(Item_1407E9270));
    if (nItems == pThis->tItemNames.nSize)
    {
        for (unsigned int i = 0; i < nItems; ++i)
            pItem[i].tName = pThis->tItemNames.pData[i].Id();
    }
    if (!sub_00000001407E9980(&pThis->tIds, pThis->tNames.nSize))
        return false;
    for (unsigned int i = 0; i < pThis->tIds.nSize; ++i)
        ((NameId_1407E9270*)pThis->tIds.pData)[i] = pThis->tNames.pData[i].Id2();
    return true;
}
