#include "D2Assert.h"

struct PlayerData_140333B90
{
    char _unk0x000[0x1E8];
    void* p1E8;                     // 0x1E8
};

struct D2UnitStrc
{
    int type;                       // 0x00
    char _unk0x04[0xC];
    PlayerData_140333B90* data;     // 0x10
};

struct Node_140333B90
{
    void* p0;
    void* p8;                       // 0x08
};

Node_140333B90* sub_00000001403331D0(D2UnitStrc* pPlayer, D2UnitStrc* pOther);   // 0x00000001403331D0

// 0x0000000140333B90
void* sub_0000000140333B90(D2UnitStrc* pUnit, void* pKey)
{
    if (!pKey)
    {
        D2_ASSERT(pUnit);
        D2_ASSERT(pUnit->type == 0);
        if (pUnit->data)
            return pUnit->data->p1E8;
    }
    Node_140333B90* pNode = sub_00000001403331D0(pUnit, (D2UnitStrc*)pKey);
    if (!pNode)
        return 0;
    return pNode->p8;
}
