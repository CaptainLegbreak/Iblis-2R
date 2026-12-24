struct D2GameStrc;
struct D2UnitStrc;
struct D2SearchStrc;
struct Search_140466350;

void sub_0000000140466350(void*, void*, D2UnitStrc*, Search_140466350*);   // 0x0000000140466350
void sub_0000000140319DF0(D2GameStrc* pGame, D2UnitStrc* pUnit, void (*pfCallback)(void*, void*, D2UnitStrc*, Search_140466350*), D2SearchStrc* pSearch, bool bFlag);   // 0x0000000140319DF0

// Search the unit's pets for the first player matching the class filter.
// 0x00000001404663A0
void sub_00000001404663A0(void* pGame, D2UnitStrc* pUnit, D2SearchStrc* pSearch)
{
    sub_0000000140319DF0(static_cast<D2GameStrc*>(pGame), pUnit, sub_0000000140466350, pSearch, false);
}
