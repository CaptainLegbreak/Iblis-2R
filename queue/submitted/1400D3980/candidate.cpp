struct Registry_1400BD800;
Registry_1400BD800* sub_00000001400BD800();   // 0x00000001400BD800
struct Record_1400C09B0 { int n00; int n04; };
struct Owner_1400C09B0;
Record_1400C09B0* sub_00000001400C09B0(Owner_1400C09B0*, int);   // 0x00000001400C09B0
struct TargetSlot { int nType; unsigned short nFlagsA; unsigned short nFlagsB; char aRest[0xC]; };
struct TargetingController
{
    void* GetSelectedTargetForSkill(int);   // 0x00000001400D3270
    char _unk0x00[0xB78];
    TargetSlot m_aSlots[9];                 // 0xB78
};

// 0x00000001400D3980
bool sub_00000001400D3980(TargetingController* pThis, int nSkill)
{
    bool bResult = true;
    Owner_1400C09B0* pOwner = (Owner_1400C09B0*)sub_00000001400BD800();
    Record_1400C09B0* pRecord = sub_00000001400C09B0(pOwner, nSkill);
    if (!pThis->GetSelectedTargetForSkill(nSkill) && pRecord->n04 >= 0)
    {
        TargetSlot& tSlot = pThis->m_aSlots[pRecord->n04];
        const bool bFlag = (pThis->m_aSlots[pRecord->n04].nFlagsA & 0x800) || (tSlot.nFlagsB & 0x800);
        if (tSlot.nType != 0 && tSlot.nType != 8 && !bFlag)
            bResult = false;
    }
    return bResult;
}
