struct D2UnitStrc;
struct D2DynamicPathStrc;

D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
void sub_0000000140341800(D2DynamicPathStrc* pPath, unsigned char nValue);   // 0x0000000140341800

// 0x00000001403B8150
void sub_00000001403B8150(D2UnitStrc* pUnit, int nValue)
{
    sub_0000000140341800(sub_000000014034AE80(pUnit), (unsigned char)nValue);
}
