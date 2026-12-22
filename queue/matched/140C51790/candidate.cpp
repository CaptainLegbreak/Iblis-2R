#include <new>

// The value held: the move constructor and the destructor are verified under these two names.
struct Object_140C51EF0
{
    char aData[0x138];
    Object_140C51EF0(Object_140C51EF0&& tOther);   // 0x0000000140C51EF0
};

struct Record_140C0B380
{
    char aData[0x138];
    ~Record_140C0B380();   // 0x0000000140C0B380
};

struct Value_140C51790
{
    char aData[0x138];
    Value_140C51790& operator=(Value_140C51790&& tOther);   // 0x0000000140C52B20
};

// An optional value with its flag after it.
struct Optional_140C51790
{
    Value_140C51790 tValue;                 // 0x000
    bool bHasValue;                         // 0x138

    void Construct(Optional_140C51790& tFrom)
    {
        new (&tValue) Object_140C51EF0(static_cast<Object_140C51EF0&&>(*(Object_140C51EF0*)&tFrom.tValue));
        bHasValue = true;
    }

    void Reset()
    {
        if (bHasValue)
            ((Record_140C0B380*)&tValue)->~Record_140C0B380();
        bHasValue = false;
    }
};

// Swaps two optional values (std::optional::swap).
// 0x0000000140C51790
void sub_0000000140C51790(Optional_140C51790* pLeft, Optional_140C51790* pRight)
{
    if (pLeft->bHasValue && pRight->bHasValue)
    {
        Object_140C51EF0 tTemp(static_cast<Object_140C51EF0&&>(*(Object_140C51EF0*)&pLeft->tValue));
        pLeft->tValue = static_cast<Value_140C51790&&>(pRight->tValue);
        pRight->tValue = static_cast<Value_140C51790&&>(*(Value_140C51790*)&tTemp);
        ((Record_140C0B380*)&tTemp)->~Record_140C0B380();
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
