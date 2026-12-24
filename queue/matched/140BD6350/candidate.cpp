#include <new>

// The value held: the move constructor and the destructor are verified under these two names.
struct Object_140BD6AB0
{
    char aData[0x138];
    Object_140BD6AB0(Object_140BD6AB0&& tOther);   // 0x0000000140BD6AB0
};

struct Record_140B906B0
{
    char aData[0x138];
    ~Record_140B906B0();   // 0x0000000140B906B0
};

struct Value_140BD6350
{
    char aData[0x138];
    Value_140BD6350& operator=(Value_140BD6350&& tOther);   // 0x0000000140BD76E0
};

// An optional value with its flag after it.
struct Optional_140BD6350
{
    Value_140BD6350 tValue;                 // 0x000
    bool bHasValue;                         // 0x138

    void Construct(Optional_140BD6350& tFrom)
    {
        new (&tValue) Object_140BD6AB0(static_cast<Object_140BD6AB0&&>(*(Object_140BD6AB0*)&tFrom.tValue));
        bHasValue = true;
    }

    void Reset()
    {
        if (bHasValue)
            ((Record_140B906B0*)&tValue)->~Record_140B906B0();
        bHasValue = false;
    }
};

// Swaps two optional values (std::optional::swap).
// 0x0000000140BD6350
void sub_0000000140BD6350(Optional_140BD6350* pLeft, Optional_140BD6350* pRight)
{
    if (pLeft->bHasValue && pRight->bHasValue)
    {
        Object_140BD6AB0 tTemp(static_cast<Object_140BD6AB0&&>(*(Object_140BD6AB0*)&pLeft->tValue));
        pLeft->tValue = static_cast<Value_140BD6350&&>(pRight->tValue);
        pRight->tValue = static_cast<Value_140BD6350&&>(*(Value_140BD6350*)&tTemp);
        ((Record_140B906B0*)&tTemp)->~Record_140B906B0();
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
