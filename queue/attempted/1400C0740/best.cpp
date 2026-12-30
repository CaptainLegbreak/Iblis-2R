struct ObjectDesc_1400C0520
{
    char pad00[0x18];
};
struct ObjectOwner_1400C0520;
bool sub_00000001400C0520(const ObjectDesc_1400C0520* pDesc, void* pUnused, ObjectOwner_1400C0520* pOwner);   // 0x00000001400C0520
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Settings_077F30
{
    char pad00[8];
    unsigned int nTime;                     // 0x08
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

struct Controller_1400C0740
{
    char pad00[0x24];
    int nSkill;                             // 0x24
    char pad28[0x40];
    unsigned int nLastRumble;               // 0x68
    char pad6C[0x4C];
};
struct SkillRumble_1400C0740
{
    char pad00[0x38];
    unsigned int nPause;                    // 0x38
    ObjectDesc_1400C0520 tUse;              // 0x3C
    ObjectDesc_1400C0520 tHit;              // 0x54
    char pad6C[0xC];
};
struct Controllers_1400C0740
{
    char pad0000[0xD28];
    Controller_1400C0740 aControllers[8];   // 0x0D28
    char pad12E8[0x94];
    ObjectDesc_1400C0520 tFirst;            // 0x137C
    ObjectDesc_1400C0520 tSecond;           // 0x1394
    ObjectDesc_1400C0520 tThird;            // 0x13AC
    ObjectDesc_1400C0520 tAnySkill;         // 0x13C4
    ObjectDesc_1400C0520 tSixth;            // 0x13DC
    ObjectDesc_1400C0520 tSeventh;          // 0x13F4
    char pad140C[0x204];
    SkillRumble_1400C0740* pSkills;         // 0x1610
    char pad1618[0xC928];
    char tQueue[8];                         // 0xDF40

    ObjectOwner_1400C0520* GetQueue() { return reinterpret_cast<ObjectOwner_1400C0520*>(tQueue); }
};
inline unsigned int GetTime() { return g_0000000141D22448->nTime; }

// Lets a controller rumble for an event, when one is in use; a skill's own rumble waits until its pause is over.
// 0x00000001400C0740
void sub_00000001400C0740(Controllers_1400C0740* pThis, unsigned int nController, int nRumble, int nSkill)
{
    if (!g_0000000141DCF25F)
        return;
    Controller_1400C0740* const pController = &pThis->aControllers[nController];
    switch (nRumble)
    {
    case 0:
        break;
    case 1:
        sub_00000001400C0520(&pThis->tFirst, nullptr, pThis->GetQueue());
        return;
    case 2:
        sub_00000001400C0520(&pThis->tSecond, nullptr, pThis->GetQueue());
        return;
    case 3:
        sub_00000001400C0520(&pThis->tThird, nullptr, pThis->GetQueue());
        return;
    case 4:
    {
        const unsigned int nLast = pController->nLastRumble;
        bool bRumble = nLast == 0;
        if (nSkill == -1)
        {
            nSkill = pController->nSkill;
            bRumble = true;
        }
        else if (nLast != 0 && pThis->pSkills[nSkill].nPause != 0)
        {
            bRumble = GetTime() - nLast > pThis->pSkills[nSkill].nPause;
        }
        if (bRumble)
        {
            pController->nLastRumble = GetTime();
            bool bDone = false;
            if (nSkill != -1)
            {
                const SkillRumble_1400C0740& rSkill = pThis->pSkills[nSkill];
                bDone = sub_00000001400C0520(&rSkill.tUse, nullptr, pThis->GetQueue());
            }
            if (!bDone)
                sub_00000001400C0520(&pThis->tAnySkill, nullptr, pThis->GetQueue());
        }
        break;
    }
    case 5:
        if (nSkill != -1)
            sub_00000001400C0520(&pThis->pSkills[nSkill].tHit, nullptr, pThis->GetQueue());
        break;
    case 6:
        sub_00000001400C0520(&pThis->tSixth, nullptr, pThis->GetQueue());
        return;
    case 7:
        sub_00000001400C0520(&pThis->tSeventh, nullptr, pThis->GetQueue());
        return;
    default:
        sub_0000000140B57020("\"Rumble\"", 4, "<>", 0, "Invalid rumble type %d", nRumble);
    }
}
