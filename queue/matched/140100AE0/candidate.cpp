#pragma pack(push, 1)
struct Key_100AE0
{
    unsigned char nKind;
    unsigned char nSub;
    int nId;
};
#pragma pack(pop)

struct Unit;
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
struct Unit_1400C5930;
void sub_00000001400C5930(Unit_1400C5930* pUnit);   // 0x00000001400C5930

// 0x0000000140100AE0
void sub_0000000140100AE0(const Key_100AE0* pKey)
{
    Key_100AE0 tKey = *pKey;
    void* pEntry = ((void*)sub_000000014006DD30(tKey.nId, tKey.nSub));
    if (pEntry)
        sub_00000001400C5930((Unit_1400C5930*)pEntry);
}
