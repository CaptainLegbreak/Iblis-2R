struct D2UnitStrc;
int sub_000000014024D2D0(D2UnitStrc* pUnit,int includeDead);   // 0x000000014024D2D0

// 0x000000014006B7E0
int sub_000000014006B7E0(void* unused, void* p)
{
    return sub_000000014024D2D0((D2UnitStrc*)p, 0) != 0;
}
