// 0x00000001401E66C0  D2Client\src\UI\Widgets\HireablesPanel.cpp
// D2R-only (hireables panel). The string id a hireable shows for one of its four slots: the slot's own (record
// +0xBE, a word each) unless it is empty or 0x1506, else the record's default (+0x10). The record comes from the
// local player's data-table set, or the default set when there is no player.

struct D2UnitStrc;
class HireablesPanel;

struct HireablesRecord
{
    char _unk0x00[0x10];
    unsigned short wDefaultString;                     // +0x10
    char _unk0x12[0xC0 - 0x12];
    unsigned short wSlotStrings[4];                    // +0xC0 (indexed from 1, so the array starts at +0xBE)
};

struct D2ClientGlobalsStrc
{
    char _unk0x000[0x9CF];
    unsigned char nDataFlag;                           // +0x9CF
};

int sub_000000014008B2D0_GetLocalPlayerId();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480_GetPlayer(int nUnitId);   // 0x000000014009A480
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2ClientGlobalsStrc* sub_0000000140076010_GetClientGlobals();   // 0x0000000140076010
HireablesRecord* sub_000000014013A4F0_GetHireablesRecord(unsigned char nDataFlag, int nId);   // 0x000000014013A4F0

// 0x00000001401E66C0
unsigned short sub_00000001401E66C0_GetSlotString(HireablesPanel*, int nId, int nSlot)
{
    const unsigned char nDataFlag = sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId())
        ? UNITS_GetDataSet(sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId()))
        : sub_0000000140076010_GetClientGlobals()->nDataFlag;
    HireablesRecord* pRecord = sub_000000014013A4F0_GetHireablesRecord(nDataFlag, nId);
    if (!pRecord)
    {
        return 0;
    }

    if (nSlot >= 1 && nSlot <= 4)
    {
        const unsigned short wString = pRecord->wSlotStrings[nSlot - 1];
        if (wString && wString != 0x1506)
        {
            return wString;
        }
    }
    return pRecord->wDefaultString;
}
