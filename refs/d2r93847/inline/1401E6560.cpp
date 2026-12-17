// 0x00000001401E6560  D2Client\src\UI\Widgets\HireablesPanel.cpp
// D2R-only (hireables panel). The icon slot of a pet: its PetType.txt record (from the local player's data tables,
// or the client's when there is no player) gives up to four classes with their icon names (+0xB6, +0x33 on);
// the slot is the first whose class is the pet's and whose name is set, else 0. Loads the icon (format at
// 0x14235B8A8) into the panel's cache (+0x1E0, five per pet type) when it is not loaded yet; returns its index,
// or -1 for an unknown type.

struct D2UnitStrc;

struct D2ClientGlobalsStrc
{
    char _unk0x000[0x9CF];
    unsigned char nDataFlag;                           // +0x9CF
};

struct PetTypeIcon
{
    char szName[0x20];
};

struct PetTypeRecord
{
    char _unk0x00[0x04];
    unsigned char nFlags;                              // +0x04
    char _unk0x05[0x13 - 0x05];
    PetTypeIcon tIcons[5];                             // +0x13
    char _unk0xB3[0xB4 - 0xB3];
    unsigned short wClasses[5];                        // +0xB4
};

struct HireablesIcon
{
    char _unk0x00[0x10];
};

struct HireablesPanel
{
    char _unk0x000[0x1E0];
    HireablesIcon* pIcons;                             // +0x1E0
};

extern const unsigned char gDemonClassMask;   // 0x0000000141D996E4
extern const char* gszHireablesIconFormat_14235B8A8;   // 0x000000014235B8A8

int sub_000000014008B2D0_GetLocalPlayerId();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480_GetPlayer(int nUnitId);   // 0x000000014009A480
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2ClientGlobalsStrc* sub_0000000140076010_GetClientGlobals();   // 0x0000000140076010
PetTypeRecord* sub_000000014013A4F0_GetPetTypeRecord(unsigned char nDataFlag, int nPetClass);   // 0x000000014013A4F0
int sub_000000014013AA80_GetPetClassId(int nPetId);   // 0x000000014013AA80
bool sub_0000000140858960_IsLoaded(HireablesIcon* pIcon);   // 0x0000000140858960
void sub_00000001400EEB40_Format(char* szBuffer, const char* szFormat, const char* szName);   // 0x00000001400EEB40
void sub_0000000140858150_Load(HireablesIcon* pIcon, const char* szPath);   // 0x0000000140858150

// 0x00000001401E6560
int sub_00000001401E6560_GetPetIcon(HireablesPanel* pPanel, int nPetType, int nPetId, bool* pbFlag, int* pnSlot)
{
    const unsigned char nDataFlag = sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId())
        ? UNITS_GetDataSet(sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId()))
        : sub_0000000140076010_GetClientGlobals()->nDataFlag;
    PetTypeRecord* pRecord = sub_000000014013A4F0_GetPetTypeRecord(nDataFlag, nPetType);
    if (!pRecord)
    {
        return -1;
    }

    if (pbFlag)
    {
        *pbFlag = (pRecord->nFlags & gDemonClassMask) != 0;
    }

    const int nClassId = sub_000000014013AA80_GetPetClassId(nPetId);
    int nSlot = 0;
    for (int i = 1; i < 5; ++i)
    {
        if (nClassId == pRecord->wClasses[i] && pRecord->tIcons[i].szName[0])
        {
            nSlot = i;
            break;
        }
    }

    if (pnSlot)
    {
        *pnSlot = nSlot;
    }

    const int nIndex = nSlot + 5 * nPetType;
    if (!sub_0000000140858960_IsLoaded(&pPanel->pIcons[nIndex]))
    {
        char szPath[0x110];
        sub_00000001400EEB40_Format(szPath, gszHireablesIconFormat_14235B8A8, pRecord->tIcons[nSlot].szName);
        sub_0000000140858150_Load(&pPanel->pIcons[nIndex], szPath);
    }

    return nIndex;
}
