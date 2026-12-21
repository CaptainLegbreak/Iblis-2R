struct Inner_1405A26B0;
void Payload_1402A5F60(Inner_1405A26B0* pDst, Inner_1405A26B0* pSrc);   // 0x0000000140088E90

struct Entry_140C1A010;
void sub_0000000140C1A010(Entry_140C1A010* pFirst, Entry_140C1A010* pLast);   // 0x0000000140C1A010

struct Message_00000001411765B0
{
    virtual ~Message_00000001411765B0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();

    void MergeFrom(const Message_00000001411765B0& from);   // 0x00000001411765B0

    Message_00000001411765B0& operator=(const Message_00000001411765B0& from)
    {
        if (&from != this)
        {
            Clear();
            MergeFrom(from);
        }
        return *this;
    }

    char _unk0x08[0x20];
};

struct String_140C69840
{
    long long aData[10];

    String_140C69840& operator=(String_140C69840& tRight)
    {
        Payload_1402A5F60(reinterpret_cast<Inner_1405A26B0*>(this), reinterpret_cast<Inner_1405A26B0*>(&tRight));
        return *this;
    }
};

struct Element_140C69840
{
    Message_00000001411765B0 tMessage;      // 0x00

    String_140C69840 tName;                 // 0x28
    int n78;                                // 0x78
    bool b7C;                               // 0x7C
    long long n80;                          // 0x80
    long long n88;                          // 0x88
    bool b90;                               // 0x90
    long long n98;                          // 0x98
};

struct Array_140C69840
{
    Element_140C69840* pData;               // 0x00
    unsigned long long nCount;              // 0x08

    Element_140C69840* sub_0000000140C69840(Element_140C69840* pWhere);
};

// Erases the element at pWhere: shifts the later ones down by assignment, destroys the leftover tail and drops the
// count; returns pWhere.
// 0x0000000140C69840
Element_140C69840* Array_140C69840::sub_0000000140C69840(Element_140C69840* pWhere)
{
    Element_140C69840* pDest = pWhere;
    Element_140C69840* pEnd = pData + nCount;
    for (Element_140C69840* pSource = pWhere + 1; pSource != pEnd; ++pSource, ++pDest)
        *pDest = *pSource;
    sub_0000000140C1A010((Entry_140C1A010*)pDest, (Entry_140C1A010*)(pData + nCount));
    --nCount;
    return pWhere;
}
