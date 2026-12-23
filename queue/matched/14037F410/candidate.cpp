#include "D2Assert.h"

struct PlayerData_14037F410
{
    char _unk0x000[0x1E8];
    void* p1E8;                     // 0x1E8
};

struct D2UnitStrc
{
    int type;                       // 0x00
    char _unk0x04[0xC];
    PlayerData_14037F410* data;     // 0x10
};

struct Node_14037F410
{
    void* p0;
    void* p8;                       // 0x08
};

Node_14037F410* sub_000000014037EA50(D2UnitStrc* pPlayer, D2UnitStrc* pOther);   // 0x000000014037EA50

// 0x000000014037F410
void* sub_000000014037F410(D2UnitStrc* pUnit, void* pKey)
{
    if (!pKey)
    {
        D2_ASSERT(pUnit);
        D2_ASSERT(pUnit->type == 0);
        if (pUnit->data)
            return pUnit->data->p1E8;
    }
    Node_14037F410* pNode = sub_000000014037EA50(pUnit, (D2UnitStrc*)pKey);
    if (!pNode)
        return 0;
    return pNode->p8;
}
