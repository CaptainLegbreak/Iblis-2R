struct Value_140FD3180
{
    float aValues[6];                       // 0x00
};

struct Source_140FD1480
{
    char pad00[0x60];                       // 0x00
    float fValue;                           // 0x60
};

Value_140FD3180* sub_0000000140FD3180(Value_140FD3180* pValue, float fValue);   // 0x0000000140FD3180

// 0x0000000140FD1480
void sub_0000000140FD1480(Source_140FD1480* pSource, Value_140FD3180* pResult)
{
    Value_140FD3180 tValue;
    *pResult = *sub_0000000140FD3180(&tValue, pSource->fValue);
}
