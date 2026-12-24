import itertools
H='''struct NameId_140778150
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
%s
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
    TEXT* pData;                            // 0x00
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

// Makes the name ids of the object's items and names from their texts. False when there is no room for the ids.
// 0x0000000140778150
bool sub_0000000140778150(Object_140778150* pThis)
{
    pThis->nFlags &= ~8;
%s
    if (!sub_0000000140778860(&pThis->tIds, pThis->tNames.nSize))
        return false;
%s
    return true;
}
'''
TX={'a':'''struct TEXT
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
};''','b':'''struct TEXT
{
    SharedText_140778150* p;                // 0x00

    __forceinline unsigned int Length() const { return p ? p->nLength & 0x3FFFFFFF : 0; }
    __forceinline const char* Data() const
    {
        const char* x = nullptr;
        if (p)
        {
            const char* s = p->aNear;
            if (p->nLength < 0)
                s = *(const char* const*)s;
            x = s;
        }
        return x;
    }
    __forceinline NameId_140778150 Id() const;
};''','c':'''struct TEXT
{
    SharedText_140778150* p;                // 0x00

    __forceinline unsigned int Length() const { return p ? p->nLength & 0x3FFFFFFF : 0; }
    __forceinline const char* Data() const { return p ? (p->nLength >= 0 ? p->aNear : p->pFar) : nullptr; }
    __forceinline NameId_140778150 Id() const;
};'''}
ID={'n':'''const int n = Length();
    const char* s = Data();
    NameId_140778150 t;
    sub_0000000140775600(&t, s, n);
    return t;''','d':'''NameId_140778150 t;
    sub_0000000140775600(&t, Data(), Length());
    return t;''','p':'''const char* s = Data();
    const int n = Length();
    NameId_140778150 t;
    sub_0000000140775600(&t, s, n);
    return t;'''}
L1={'a':'''    Item_140778150* pItem = (Item_140778150*)pThis->tItemData.pData;
    const unsigned int nItems = (unsigned int)((unsigned long long)pThis->tItemData.nSize * 4 / sizeof(Item_140778150));
    if (nItems == pThis->tItemNames.nSize)
    {
        for (unsigned int i = 0; i < nItems; ++i)
            pItem[i].tName = pThis->tItemNames.pData[i].Id();
    }''','b':'''    const unsigned int nItems = (unsigned int)((unsigned long long)pThis->tItemData.nSize * 4 / sizeof(Item_140778150));
    Item_140778150* pItem = (Item_140778150*)pThis->tItemData.pData;
    if (nItems == pThis->tItemNames.nSize)
    {
        for (unsigned int i = 0; i < nItems; ++i, ++pItem)
            pItem->tName = pThis->tItemNames.pData[i].Id();
    }'''}
L2={'a':'''    for (unsigned int i = 0; i < pThis->tIds.nSize; ++i)
        ((NameId_140778150*)pThis->tIds.pData)[i] = pThis->tNames.pData[i].Id();'''}
def gen():
    for t,i,a,b in itertools.product(TX,ID,L1,L2):
        s=(H%(TX[t],L1[a],L2[b])).replace('TEXT','Text_140778150').replace('// Makes the name ids','__forceinline NameId_140778150 Text_140778150::Id() const\n{\n    %s\n}\n\n// Makes the name ids'%ID[i])
        yield t+i+a+b,s
