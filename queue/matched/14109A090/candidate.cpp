// Copy constructor: the first member is copied by its own helper, then the item list at +0x28 is cleared and
// filled from the source's list.
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Item_1406B48B0
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Reset();
};

struct List_1406B48B0
{
    void MergeFrom(const List_1406B48B0& other);   // 0x0000000141088680
    Item_1406B48B0** ppItems;   // 0x00
    int nCount;                 // 0x08
    int nUnk0C;                 // 0x0C
    int nUnk10;                 // 0x10

    List_1406B48B0()
        : ppItems(nullptr), nCount(0), nUnk0C(0), nUnk10(0)
    {
    }

    List_1406B48B0& operator=(const List_1406B48B0& tOther);
};

void sub_00000001406B48B0(List_1406B48B0* pThis);   // 0x00000001406B48B0

inline List_1406B48B0& List_1406B48B0::operator=(const List_1406B48B0& tOther)
{
    if (&tOther != this)
    {
        sub_00000001406B48B0(this);
        this->MergeFrom(*(const List_1406B48B0*)(&tOther));
    }
    return *this;
}

// A tagged value whose copy starts empty (1) and is filled by its helper.
struct Tagged_000000014109A090
{
    unsigned long long nValue;

    Tagged_000000014109A090(const Tagged_000000014109A090& tOther)
        : nValue(1)
    {
        sub_000000014006E5A0((Storage_14006E5A0*)&nValue, (Storage_14006E5A0*)&tOther.nValue);
    }
};

struct Message_000000014109A090
{
    Tagged_000000014109A090 tObject;        // 0x00
    char aUnk08[0x28 - 0x08];
    List_1406B48B0 tList;                   // 0x28

    Message_000000014109A090(const Message_000000014109A090& tOther);
};

// 0x000000014109A090
Message_000000014109A090::Message_000000014109A090(const Message_000000014109A090& tOther)
    : tObject(tOther.tObject)
{
    tList = tOther.tList;
}
