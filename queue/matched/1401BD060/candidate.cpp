struct D2UnitStrc;
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0

// 0x00000001401BD060
void sub_00000001401BD060(void* p1, void* p2, int n3)
{
    sub_000000014029D1C0((D2UnitStrc*)p2, n3, 0);
}
