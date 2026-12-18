// 0x0000000141808780  constructs the object from a default value (0x141814930) with flag 1 (0x141814680)
// D2R-only (bgs-sdk area): a temporary built by 0x141814930 is passed by address to 0x141814680 with 1.

struct sub_0000000141808780_Value
{
    void* p0;
};

struct sub_0000000141808780_Object
{
    void* sub_0000000141814680(sub_0000000141808780_Value* pValue, int nFlag);   // 0x0000000141814680
};

void sub_0000000141814930(sub_0000000141808780_Value* pValue);   // 0x0000000141814930

// 0x0000000141808780
sub_0000000141808780_Object* sub_0000000141808780(sub_0000000141808780_Object* pObject)
{
    sub_0000000141808780_Value tValue;
    sub_0000000141814930(&tValue);
    pObject->sub_0000000141814680(&tValue, 1);
    return pObject;
}
