struct D2UnitStrc;
struct D2PropertyStrc;
int sub_00000001403D5580(unsigned char, int, D2UnitStrc*, D2UnitStrc*, const D2PropertyStrc*, int, int, int, int, int, void*); // 0x00000001403D5580
// 0x00000001403CD330
int sub_00000001403CD330(unsigned char nDataSet, int nOp, D2UnitStrc* pOwner, D2UnitStrc* pItem, const D2PropertyStrc* pProperty, int nStat, int bRemove, int nState, int nFlags, void* pContext)
{
    return sub_00000001403D5580(nDataSet, nOp, pOwner, pItem, pProperty, nStat, bRemove, 0, nState, nFlags, pContext);
}
