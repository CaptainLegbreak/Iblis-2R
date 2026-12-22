struct Owner_1400CB210
{
    char pad0[0x14];
    unsigned int nFlags;            // 0x14
};
struct Link_1400CB210
{
    char pad0[0x18];
    Owner_1400CB210* pOwner;        // 0x18
};
struct State_1400CB210
{
    unsigned int nFlags;            // 0x00
};
struct Path_1400CB210
{
    char pad0[0x448];
    State_1400CB210* pState;        // 0x448
};
struct Data_1400CB210
{
    char pad0[0xA0];
    int nActive;                    // 0xA0
};
struct ClassInfo_1400CB210
{
    int nMode;                      // 0x00
    int unk0x04[2];
};
extern ClassInfo_1400CB210 g_00000001419D5240[];   // 0x00000001419D5240

struct Unit_1400CB210
{
    int nType;                      // 0x00
    char pad04[8];
    unsigned int nClassId;          // 0x0C
    char pad10[0x28];
    Data_1400CB210* pData;          // 0x38
    char pad40[0x38];
    Path_1400CB210* pPath;          // 0x78
    char pad80[0x80];
    Link_1400CB210* pLink;          // 0x100
    char pad108[0x1C];
    unsigned int nFlags;            // 0x124
};
int* sub_00000001400CFD20(Unit_1400CB210* pUnit);   // 0x00000001400CFD20

// 0x00000001400CB210
bool sub_00000001400CB210(Unit_1400CB210* pUnit)
{
    switch (pUnit->nType) {
    case 0: {
        bool bResult = false;
        int nMode = g_00000001419D5240[pUnit->nClassId].nMode;
        if (nMode == 1)
            bResult = true;
        else if (nMode == 2 && pUnit->pLink && pUnit->pLink->pOwner)
            { const unsigned int nFlags = *(unsigned int volatile*)&pUnit->pLink->pOwner->nFlags; bResult = nFlags & 1; }
        return bResult;
    }
    case 1: {
        int* pMonster = sub_00000001400CFD20(pUnit);
        if (pMonster) {
            if (pUnit->pLink && pUnit->pLink->pOwner && (pUnit->pLink->pOwner->nFlags & 1))
                return true;
            switch (*pMonster) {
            case 1:
                return true;
            }
        }
        break;
    }
    case 3:
        if (!(pUnit->nFlags & 0x800000)
            && !(pUnit->pPath && pUnit->pPath->pState && (pUnit->pPath->pState->nFlags & 9) == 1)
            && pUnit->pData->nActive)
            return true;
        break;
    }
    return false;
}
