void* sub_00000001400DD730(unsigned char nType, int nId);   // 0x00000001400DD730

struct sub_00000001403FD2B0_Owner
{
    char unk0x000[0x106];   // +0x000
    unsigned char nType;    // +0x106
};

struct sub_00000001403FD2B0_Data
{
    char unk0x00[0x30];     // +0x00
    unsigned char bFlag;    // +0x30
};

struct sub_00000001403FD2B0_Unit
{
    int nUnitType;                              // +0x00, 3 for a missile
    int nClassId;                               // +0x04
    char unk0x08[0x10 - 0x08];
    sub_00000001403FD2B0_Data* pData;           // +0x10
};

struct sub_00000001403FD2B0_Entry
{
    char unk0x00[0x68];     // +0x00
    int nValue;             // +0x68
};

void sub_00000001403F3F50(sub_00000001403FD2B0_Owner* pOwner, sub_00000001403FD2B0_Unit* pUnit, int nValue);   // 0x00000001403F3F50

// Looks up the entry for the unit's class (or -1 without a unit); with no extra argument, and unless the unit is a
// missile whose flag at 0x30 of its data is set, passes the entry's value at 0x68 on to sub_1403F3F50.
// 0x00000001403FD2B0
int sub_00000001403FD2B0(sub_00000001403FD2B0_Owner* pOwner, sub_00000001403FD2B0_Unit* pUnit, void* pExtra)
{
    sub_00000001403FD2B0_Entry* pEntry = (sub_00000001403FD2B0_Entry*)sub_00000001400DD730(pOwner->nType, pUnit ? pUnit->nClassId : -1);
    if (pEntry && !pExtra)
    {
        if (pUnit && pUnit->nUnitType == 3 && pUnit->pData)
        {
            unsigned char* pFlag = &pUnit->pData->bFlag;
            if (pFlag && *pFlag)
                return 0;
        }
        sub_00000001403F3F50(pOwner, pUnit, pEntry->nValue);
    }
    return 0;
}
