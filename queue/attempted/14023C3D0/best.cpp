#include "D2Assert.h"

struct Info_14023C3D0
{
    char _unk0x00[0x2C];
    int nId;                        // 0x2C
};

struct Node_14023C3D0
{
    char _unk0x00[0x08];
    Node_14023C3D0* pNext;          // 0x08
    int nActive;                    // 0x10
    char _unk0x14[0x0C];
    Info_14023C3D0* pInfo;          // 0x20
};

struct Data_14023C3D0
{
    char _unk0x00[0x78];
    Node_14023C3D0* pFirst;         // 0x78
};

struct Unit_14023C3D0
{
    char _unk0x00[0x18];
    Data_14023C3D0* pData;          // 0x18
};

struct Key_14023C3D0
{
    char _unk0x00[0x04];
    int nId;                        // 0x04
};

// Finds the unit's entry whose id matches the key's (as a byte, 0xFF with no key); null unless that entry is active.
// 0x000000014023C3D0
Info_14023C3D0* sub_000000014023C3D0(Unit_14023C3D0* pUnit, Key_14023C3D0* pKey)
{
    D2_ASSERT(pUnit);
    Node_14023C3D0* pNode = pUnit->pData->pFirst;
    int nId = -1;
    if (pKey)
        nId = pKey->nId;
    for (; pNode; pNode = pNode->pNext)
    {
        if (pNode->pInfo->nId == static_cast<unsigned char>(nId))
            return pNode->nActive ? pNode->pInfo : nullptr;
    }
    return nullptr;
}
