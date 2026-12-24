struct D2UnitStrc;
int sub_000000014024D2D0(D2UnitStrc* pUnit,int includeDead);   // 0x000000014024D2D0
int sub_0000000140296280(void* pUnit, void* pData);   // 0x0000000140296280

// 0x000000014036A6F0
int sub_000000014036A6F0(void* pGame, void* pUnit, void* pData)
{
    if (sub_000000014024D2D0((D2UnitStrc*)pUnit, 0))
        return sub_0000000140296280(pUnit, pData);

    return 0;
}
