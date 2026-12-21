struct D2GameStrc;
struct D2UnitStrc;
struct D2SearchStrc;
struct Search_1404B1E00;

void sub_00000001404B1E00(void*, void*, D2UnitStrc*, Search_1404B1E00*);   // 0x00000001404B1E00
void sub_0000000140365260(D2GameStrc* pGame, D2UnitStrc* pUnit, void (*pfCallback)(void*, void*, D2UnitStrc*, Search_1404B1E00*), D2SearchStrc* pSearch, bool bFlag);   // 0x0000000140365260

// Search the unit's pets for the first player matching the class filter.
// 0x00000001404B1E50
void sub_00000001404B1E50(void* pGame, D2UnitStrc* pUnit, D2SearchStrc* pSearch)
{
    sub_0000000140365260(static_cast<D2GameStrc*>(pGame), pUnit, sub_00000001404B1E00, pSearch, false);
}
