struct Inner_140533D80;
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct Entry_140B9F340;
void sub_0000000140B9F340(Entry_140B9F340* pFirst, Entry_140B9F340* pLast);   // 0x0000000140B9F340

struct Message_00000001410F2100
{
    virtual ~Message_00000001410F2100();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();

    void MergeFrom(const Message_00000001410F2100& from);   // 0x00000001410F2100

    Message_00000001410F2100& operator=(const Message_00000001410F2100& from)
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

struct String_140BEE3F0
{
    long long aData[10];

    String_140BEE3F0& operator=(String_140BEE3F0& tRight)
    {
        reinterpret_cast<String_14007A040*>(this)->MoveFrom(*reinterpret_cast<String_14007A040*>(&tRight));
        return *this;
    }
};

struct Element_140BEE3F0
{
    Message_00000001410F2100 tMessage;      // 0x00

    String_140BEE3F0 tName;                 // 0x28
    int n78;                                // 0x78
    bool b7C;                               // 0x7C
    long long n80;                          // 0x80
    long long n88;                          // 0x88
    bool b90;                               // 0x90
    long long n98;                          // 0x98
};

struct Array_140BEE3F0
{
    Element_140BEE3F0* pData;               // 0x00
    unsigned long long nCount;              // 0x08

    Element_140BEE3F0* sub_0000000140BEE3F0(Element_140BEE3F0* pWhere);
};

// Erases the element at pWhere: shifts the later ones down by assignment, destroys the leftover tail and drops the
// count; returns pWhere.
// 0x0000000140BEE3F0
Element_140BEE3F0* Array_140BEE3F0::sub_0000000140BEE3F0(Element_140BEE3F0* pWhere)
{
    Element_140BEE3F0* pDest = pWhere;
    Element_140BEE3F0* pEnd = pData + nCount;
    for (Element_140BEE3F0* pSource = pWhere + 1; pSource != pEnd; ++pSource, ++pDest)
        *pDest = *pSource;
    sub_0000000140B9F340((Entry_140B9F340*)pDest, (Entry_140B9F340*)(pData + nCount));
    --nCount;
    return pWhere;
}
