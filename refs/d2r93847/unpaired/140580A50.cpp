struct D2GameStrc;
struct D2UnitStrc;

int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int nLine, const char* szFile);   // 0x000000014036E2D0

// 0x0000000140580A50
bool sub_0000000140580A50(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
#line 798 "D2Game\\src\\Skills\\SkillItem.cpp"
    return ITEMS_CheckItemFlag(pItem, 0x10, __LINE__, __FILE__) == 0;
}
