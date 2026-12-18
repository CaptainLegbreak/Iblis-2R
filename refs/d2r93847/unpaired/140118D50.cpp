// 0x0000000140118D50  D2Client\src\UI\spellsel.cpp  (D2R-only)
// Assigns the skill bound to a hotkey slot to the left or right hand (or clears it), tells the server, and remembers
// the last right-hand slot. The slot getter (line 51, MAX_HOTKEYS 16) reads the second table when
// 0x140077E10 says so, offset by 0x1401195C0.
struct D2UnitStrc;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0

struct D2HotkeySlotStrc
{
    int nSkillId;                                    // +0x00
    int nOwnerGUID;                                  // +0x04
    unsigned char bLeft;                             // +0x08
    char _unk0x09[0x13];
};

struct D2HotkeyOwnerStrc
{
    int nUnk0x00;
    int nOwnerGUID;                                  // +0x04
};

struct D2PlayerDataStrc
{
    char _unk0x000[0x210];
    int nLeftSkillTime;                              // +0x210
    int nRightSkillTime;                             // +0x214
};

extern D2HotkeySlotStrc g_0000000142A488D0[16];   // 0x0000000142A488D0
extern D2HotkeySlotStrc g_0000000142A48A90[16];   // 0x0000000142A48A90
extern int g_0000000142A48E10;   // 0x0000000142A48E10

bool sub_0000000140077E10();   // 0x0000000140077E10
int sub_00000001401195C0();   // 0x00000001401195C0
bool sub_00000001400CBE90();   // 0x00000001400CBE90
int sub_0000000140117D20(int nSlot);   // 0x0000000140117D20
D2HotkeyOwnerStrc* sub_0000000140119690(int nSlot);   // 0x0000000140119690
int sub_00000001401187A0(int nSkillId, int nOwnerGUID);   // 0x00000001401187A0
int sub_000000014008B2D0();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
void sub_00000001400EC730(unsigned char nHeader, int nValue, int nOwnerGUID);   // 0x00000001400EC730
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
void SKILLS_SetLeftActiveSkill(D2UnitStrc* pUnit, int nSkillId, unsigned int nOwnerGUID);   // 0x000000014033EC70
void SKILLS_SetRightActiveSkill(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID);   // 0x000000014033EF10
int sub_000000014008F220();   // 0x000000014008F220

static __forceinline D2HotkeySlotStrc* SPELLSEL_GetHotkeySlot(int index)
{
    if (!(index >= 0 && index < 16))
    {
        if ([](...) -> bool
        {
#line 51 "D2Client\\src\\UI\\spellsel.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: index >= 0 && index < MAX_HOTKEYS" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }

    if (sub_0000000140077E10())
    {
        return &g_0000000142A48A90[sub_00000001401195C0() + index];
    }

    return &g_0000000142A488D0[index];
}

// 0x0000000140118D50
bool sub_0000000140118D50(int nSlot, bool bClear)
{
    if (SPELLSEL_GetHotkeySlot(nSlot)->nSkillId == -1 || sub_00000001400CBE90())
    {
        return false;
    }

    int nSkillId = sub_0000000140117D20(nSlot);
    const unsigned char bLeft = SPELLSEL_GetHotkeySlot(nSlot)->bLeft;
    int nOwnerGUID = sub_0000000140119690(nSlot)->nOwnerGUID;
    if (bClear)
    {
        nSkillId = 0;
        nOwnerGUID = -1;
    }

    const bool bResult = sub_00000001401187A0(nSkillId, nOwnerGUID) != 0;
    if (bResult)
    {
        D2UnitStrc* pPlayer = sub_000000014009A480(sub_000000014008B2D0());
        sub_00000001400EC730(0x3C, (bLeft ? 0x80000000 : 0) | nSkillId, nOwnerGUID);
        D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
        if (bLeft)
        {
            SKILLS_SetLeftActiveSkill(pPlayer, nSkillId, nOwnerGUID);
            if (pPlayerData)
            {
                pPlayerData->nLeftSkillTime = sub_000000014008F220();
            }
        }
        else
        {
            SKILLS_SetRightActiveSkill(pPlayer, nSkillId, nOwnerGUID);
            if (pPlayerData)
            {
                pPlayerData->nRightSkillTime = sub_000000014008F220();
            }
        }
    }

    if (bResult)
    {
        g_0000000142A48E10 = !bLeft ? nSlot : g_0000000142A48E10;
    }

    return bResult;
}
