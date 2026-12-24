#pragma pack(push, 1)
struct Key_100AE0
{
    unsigned char nKind;
    unsigned char nSub;
    int nId;
};
#pragma pack(pop)

struct Unit;
Unit* sub_0000000140067470(int nUnitId, int nUnitType);   // 0x0000000140067470
struct Unit_1400AE410;
void sub_00000001400AE410(Unit_1400AE410* pUnit);   // 0x00000001400AE410

// 0x00000001400E4940
void sub_00000001400E4940(const Key_100AE0* pKey)
{
    Key_100AE0 tKey = *pKey;
    void* pEntry = ((void*)sub_0000000140067470(tKey.nId, tKey.nSub));
    if (pEntry)
        sub_00000001400AE410((Unit_1400AE410*)pEntry);
}
