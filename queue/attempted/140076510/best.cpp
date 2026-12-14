// Looks up the text record for a unit's class (or none) and returns the entry named by its text.
extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)

struct StringView_1401EB9D0
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};

struct Record14029FB60
{
    char data[0x194];
};

struct Unit_0000000140076510
{
    int nType;                  // 0x000
    int nClassId;               // 0x004
    char _unk0x008[0x1B5];
    unsigned char nSlot;        // 0x1BD
};

int sub_000000014023CA70(unsigned char nSlot, void* pContext, int nClassId);   // 0x000000014023CA70
Record14029FB60* sub_000000014029FB60(unsigned char nSlot, int nId);   // 0x000000014029FB60
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50

// 0x0000000140076510
void* sub_0000000140076510(void* pContext, Unit_0000000140076510* pUnit)
{
    unsigned char nSlot = pUnit ? pUnit->nSlot : 0;
    int nClassId = pUnit ? pUnit->nClassId : -1;
    int nId = sub_000000014023CA70(nSlot, pContext, nClassId);
    if (!nId)
        return 0;
    const char* szName = sub_000000014029FB60(nSlot, nId)->data + 0x12D;
    StringView_1401EB9D0 tName;
    tName.pData = szName;
    if (*szName)
    {
        tName.nSize = strlen(szName);
        return sub_00000001404C3C50(&tName);
    }
    tName.nSize = 0;
    return sub_00000001404C3C50(&tName);
}
