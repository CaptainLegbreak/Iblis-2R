// iblis: std:c++17
struct D2GameStrc;
struct D2UnitStrc;

void sub_0000000140507760();   // 0x0000000140507760
// iblis: differs this unit's calls need this shape (bytes equal with it; found by the C++ standard sweep)
void sub_0000000140506F90(D2GameStrc* pGame, D2UnitStrc* pUnit, void (*pfCallback)(), int* pCount);   // 0x0000000140506F90
// iblis: differs this unit's calls need this shape (bytes equal with it; found by the C++ standard sweep)

// 0x0000000140506D10
int sub_0000000140506D10(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    int nCount = 0;
    sub_0000000140506F90(pGame, pUnit, sub_0000000140507760, &nCount);
    return nCount;
}
