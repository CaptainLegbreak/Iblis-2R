struct D2UnitStrc;
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0

// 0x00000001400AE520
void sub_00000001400AE520(void* p1, void* p2, int n3)
{
    sub_00000001402554A0((D2UnitStrc*)p2, n3, 0);
}
