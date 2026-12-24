#include <new>

// The value held: the move constructor and the destructor are verified under these two names.
struct Object_140B94DF0
{
    char aData[0xDA8];
    Object_140B94DF0(Object_140B94DF0&& tOther);   // 0x0000000140B94DF0
};

struct Record_140B905F0
{
    char aData[0xDA8];
    ~Record_140B905F0();   // 0x0000000140B905F0
};

struct Value_140BD6260
{
    char aData[0xDA8];
    Value_140BD6260& operator=(Value_140BD6260&& tOther);   // 0x0000000140BD7510
};

// An optional value with its flag after it.
struct Optional_140BD6260
{
    Value_140BD6260 tValue;                 // 0x000
    bool bHasValue;                         // 0xDA8

    void Construct(Optional_140BD6260& tFrom)
    {
        new (&tValue) Object_140B94DF0(static_cast<Object_140B94DF0&&>(*(Object_140B94DF0*)&tFrom.tValue));
        bHasValue = true;
    }

    void Reset()
    {
        if (bHasValue)
            ((Record_140B905F0*)&tValue)->~Record_140B905F0();
        bHasValue = false;
    }
};

// Swaps two optional values (std::optional::swap).
// 0x0000000140BD6260
void sub_0000000140BD6260(Optional_140BD6260* pLeft, Optional_140BD6260* pRight)
{
    if (pLeft->bHasValue && pRight->bHasValue)
    {
        Object_140B94DF0 tTemp(static_cast<Object_140B94DF0&&>(*(Object_140B94DF0*)&pLeft->tValue));
        pLeft->tValue = static_cast<Value_140BD6260&&>(pRight->tValue);
        pRight->tValue = static_cast<Value_140BD6260&&>(*(Value_140BD6260*)&tTemp);
        ((Record_140B905F0*)&tTemp)->~Record_140B905F0();
    }
    else if (pLeft->bHasValue)
    {
        pRight->Construct(*pLeft);
        pLeft->Reset();
    }
    else if (pRight->bHasValue)
    {
        pLeft->Construct(*pRight);
        pRight->Reset();
    }
}
