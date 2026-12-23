struct D2UnitStrc;
int sub_0000000140294290(D2UnitStrc* pUnit,int includeDead);   // 0x0000000140294290
int sub_00000001402E01F0(void* pUnit, void* pData);   // 0x00000001402E01F0

// 0x00000001403B6420
int sub_00000001403B6420(void* pGame, void* pUnit, void* pData)
{
    if (sub_0000000140294290((D2UnitStrc*)pUnit, 0))
        return sub_00000001402E01F0(pUnit, pData);

    return 0;
}
