#include <new>

// The value held: the move constructor and the destructor are verified under these two names.
struct Object_140C0FAB0
{
    char aData[0xDA8];
    Object_140C0FAB0(Object_140C0FAB0&& tOther);   // 0x0000000140C0FAB0
};

struct Record_140C0B2C0
{
    char aData[0xDA8];
    ~Record_140C0B2C0();   // 0x0000000140C0B2C0
};

struct Value_140C516A0
{
    char aData[0xDA8];
    Value_140C516A0& operator=(Value_140C516A0&& tOther);   // 0x0000000140C52950
};

// An optional value with its flag after it.
struct Optional_140C516A0
{
    Value_140C516A0 tValue;                 // 0x000
    bool bHasValue;                         // 0xDA8

    void Construct(Optional_140C516A0& tFrom)
    {
        new (&tValue) Object_140C0FAB0(static_cast<Object_140C0FAB0&&>(*(Object_140C0FAB0*)&tFrom.tValue));
        bHasValue = true;
    }

    void Reset()
    {
        if (bHasValue)
            ((Record_140C0B2C0*)&tValue)->~Record_140C0B2C0();
        bHasValue = false;
    }
};

// Swaps two optional values (std::optional::swap).
// 0x0000000140C516A0
void sub_0000000140C516A0(Optional_140C516A0* pLeft, Optional_140C516A0* pRight)
{
    if (pLeft->bHasValue && pRight->bHasValue)
    {
        Object_140C0FAB0 tTemp(static_cast<Object_140C0FAB0&&>(*(Object_140C0FAB0*)&pLeft->tValue));
        pLeft->tValue = static_cast<Value_140C516A0&&>(pRight->tValue);
        pRight->tValue = static_cast<Value_140C516A0&&>(*(Value_140C516A0*)&tTemp);
        ((Record_140C0B2C0*)&tTemp)->~Record_140C0B2C0();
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
