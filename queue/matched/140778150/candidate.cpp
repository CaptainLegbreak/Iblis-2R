struct NameId_140778150
{
    int nId;                                // 0x00
};
// A shared text.
struct SharedText_140778150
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
struct Text_140778150
{
    SharedText_140778150* p;                // 0x00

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
    __forceinline NameId_140778150 Id() const;
    __forceinline NameId_140778150 Id2() const;
};
struct Item_140778150
{
    NameId_140778150 tName;                 // 0x00
    char aUnk04[0x10];
};
struct Array_1407736C0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
struct Floats_140778150
{
    unsigned int* pData;                    // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
struct Texts_140778150
{
    Text_140778150* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
void sub_0000000140775600(NameId_140778150* pId, const char* pText, int nLength);   // 0x0000000140775600
// iblis: differs here the result is a 4-byte name id, not a string
bool sub_0000000140778860(Array_1407736C0* p, unsigned int n);   // 0x0000000140778860

struct Object_140778150
{
    char aUnk00[0x14];
    unsigned short nFlags;                  // 0x14
    char aUnk16[0x6A];
    Floats_140778150 tItemData;             // 0x80: items of 20 bytes, counted in words
    Texts_140778150 tItemNames;             // 0x90
    Texts_140778150 tNames;                 // 0xA0
    Array_1407736C0 tIds;                   // 0xB0
};

__forceinline NameId_140778150 Text_140778150::Id() const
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
    NameId_140778150 t;
    sub_0000000140775600(&t, s, n);
    return t;
}
__forceinline NameId_140778150 Text_140778150::Id2() const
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
    NameId_140778150 t;
    sub_0000000140775600(&t, s, n);
    return t;
}

// Makes the name ids of the object's items and names from their texts. False when there is no room for the ids.
// 0x0000000140778150
bool sub_0000000140778150(Object_140778150* pThis)
{
    pThis->nFlags &= ~8;
    Item_140778150* pItem = (Item_140778150*)pThis->tItemData.pData;
    const unsigned int nItems = (unsigned int)((unsigned long long)pThis->tItemData.nSize * 4 / sizeof(Item_140778150));
    if (nItems == pThis->tItemNames.nSize)
    {
        for (unsigned int i = 0; i < nItems; ++i)
            pItem[i].tName = pThis->tItemNames.pData[i].Id();
    }
    if (!sub_0000000140778860(&pThis->tIds, pThis->tNames.nSize))
        return false;
    for (unsigned int i = 0; i < pThis->tIds.nSize; ++i)
        ((NameId_140778150*)pThis->tIds.pData)[i] = pThis->tNames.pData[i].Id2();
    return true;
}
