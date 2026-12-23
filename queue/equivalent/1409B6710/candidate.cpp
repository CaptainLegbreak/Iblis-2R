void* sub_00000001403264A0(void* pObject);   // 0x00000001403264A0
struct Vec_1409B6710 { float x, y, z; };
struct Pair_1409B6710 { Vec_1409B6710 a[2]; };
// 0x00000001409B6710
Pair_1409B6710* sub_00000001409B6710(Pair_1409B6710* pThis, const Vec_1409B6710* pFirst, const Vec_1409B6710* pSecond)
{
    for (int i = 0; i < 2; ++i)
        sub_00000001403264A0(&pThis->a[i]);
    pThis->a[0] = *pFirst;
    pThis->a[1] = *pSecond;
    return pThis;
}
