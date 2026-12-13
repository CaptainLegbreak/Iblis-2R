struct Value_141057450
{
    float aValues[6];                       // 0x00
};

struct Source_141055750
{
    char pad00[0x60];                       // 0x00
    float fValue;                           // 0x60
};

Value_141057450* sub_0000000141057450(Value_141057450* pValue, float fValue);   // 0x0000000141057450

// 0x0000000141055750
void sub_0000000141055750(Source_141055750* pSource, Value_141057450* pResult)
{
    Value_141057450 tValue;
    *pResult = *sub_0000000141057450(&tValue, pSource->fValue);
}
