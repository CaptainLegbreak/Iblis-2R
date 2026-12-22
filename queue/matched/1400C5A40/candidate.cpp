struct D2UnitStrc;
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0

// 0x00000001400C5A40
void sub_00000001400C5A40(void* p1, void* p2, int n3)
{
    sub_000000014029D1C0((D2UnitStrc*)p2, n3, 0);
}
