// Looks up the text record for a unit's class (or none) and returns the entry named by its text.
extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)

struct StringView_1401A9400
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};

struct Record14029FB60
{
    char data[0x194];
};

struct Unit_000000014006C930
{
    int nType;                  // 0x000
    int nClassId;               // 0x004
    char _unk0x008[0x1B5];
    unsigned char nSlot;        // 0x1BD
};

int sub_00000001401F7900(unsigned char nSlot, void* pContext, int nClassId);   // 0x00000001401F7900
Record14029FB60* sub_0000000140257E10(unsigned char nSlot, int nId);   // 0x0000000140257E10
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70

// 0x000000014006C930
void* sub_000000014006C930(void* pContext, Unit_000000014006C930* pUnit)
{
    unsigned char nSlot = pUnit ? pUnit->nSlot : 0;
    int nClassId = pUnit ? pUnit->nClassId : -1;
    int nId = sub_00000001401F7900(nSlot, pContext, nClassId);
    if (!nId)
        return 0;
    const char* szName = sub_0000000140257E10(nSlot, nId)->data + 0x12D;
    StringView_1401A9400 tName;
    tName.pData = szName;
    if (*szName)
    {
        tName.nSize = strlen(szName);
        return sub_0000000140477D70(&tName);
    }
    tName.nSize = 0;
    return sub_0000000140477D70(&tName);
}
