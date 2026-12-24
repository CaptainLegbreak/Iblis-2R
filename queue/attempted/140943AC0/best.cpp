void* sub_00000001402DCFB0(void* pObject);   // 0x00000001402DCFB0
struct Vec_140943AC0 { float x, y, z; };
struct Pair_140943AC0 { Vec_140943AC0 a[2]; };
// 0x0000000140943AC0
Pair_140943AC0* sub_0000000140943AC0(Pair_140943AC0* pThis, const Vec_140943AC0* pFirst, const Vec_140943AC0* pSecond)
{
    for (int i = 0; i < 2; ++i)
        sub_00000001402DCFB0(&pThis->a[i]);
    pThis->a[0] = *pFirst;
    pThis->a[1] = *pSecond;
    return pThis;
}
