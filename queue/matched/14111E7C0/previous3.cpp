// Copy constructor: the first member is copied by its own helper, then the item list at +0x28 is cleared and
// filled from the source's list.
struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Item_1407245B0
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Reset();
};

struct RepeatedPtrField_14110CA40
{
    void MergeFrom(const RepeatedPtrField_14110CA40& other);   // 0x000000014110CA40
    Item_1407245B0** ppItems;   // 0x00
    int nCount;                 // 0x08
    int nUnk0C;                 // 0x0C
    int nUnk10;                 // 0x10

    RepeatedPtrField_14110CA40()
        : ppItems(nullptr), nCount(0), nUnk0C(0), nUnk10(0)
    {
    }

    RepeatedPtrField_14110CA40& operator=(const RepeatedPtrField_14110CA40& tOther);
};

void sub_00000001407245B0(RepeatedPtrField_14110CA40* pThis);   // 0x00000001407245B0

inline RepeatedPtrField_14110CA40& RepeatedPtrField_14110CA40::operator=(const RepeatedPtrField_14110CA40& tOther)
{
    if (&tOther != this)
    {
        sub_00000001407245B0(this);
        this->MergeFrom(*(const RepeatedPtrField_14110CA40*)(&tOther));
    }
    return *this;
}

// A tagged value whose copy starts empty (1) and is filled by its helper.
struct Tagged_000000014111E7C0
{
    unsigned long long nValue;

    Tagged_000000014111E7C0(const Tagged_000000014111E7C0& tOther)
        : nValue(1)
    {
        sub_00000001400781C0((Storage_1400781C0*)&nValue, (Storage_1400781C0*)&tOther.nValue);
    }
};

struct Message_000000014111E7C0
{
    Tagged_000000014111E7C0 tObject;        // 0x00
    char aUnk08[0x28 - 0x08];
    RepeatedPtrField_14110CA40 tList;                   // 0x28

    Message_000000014111E7C0(const Message_000000014111E7C0& tOther);
};

// 0x000000014111E7C0
Message_000000014111E7C0::Message_000000014111E7C0(const Message_000000014111E7C0& tOther)
    : tObject(tOther.tObject)
{
    tList = tOther.tList;
}
