// 0x00000001401C0F10  D2Client\src\UI\LootFilter.cpp
// D2R-only (loot filter). Selects a loot filter profile by name: remembers the name as the current one (+0x20)
// when the profile exists, logs it when it doesn't, and returns the profile.

struct LootFilterProfile;

struct LootFilterString
{
    const char* pData;                                 // +0x00
    unsigned long long nLength;                        // +0x08
};

struct LootFilterConfiguration
{
    char _unk0x00[0x20];
    LootFilterString tCurrentProfile;                  // +0x20
};

LootFilterProfile* sub_00000001401BFA40_Find(LootFilterConfiguration* pConfiguration, const LootFilterString* pName);   // 0x00000001401BFA40
void sub_0000000140080CF0_Assign(LootFilterString* pString, const char* pData, unsigned long long nLength);   // 0x0000000140080CF0
void sub_000000014123B050_Log(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x000000014123B050

// 0x00000001401C0F10
LootFilterProfile* sub_00000001401C0F10_SelectProfile(LootFilterConfiguration* pConfiguration, const LootFilterString* pName)
{
    LootFilterProfile* pProfile = sub_00000001401BFA40_Find(pConfiguration, pName);
    if (pProfile)
    {
        sub_0000000140080CF0_Assign(&pConfiguration->tCurrentProfile, pName->pData, pName->nLength);
    }
    else
    {
#line 432 "D2Client\\src\\UI\\LootFilter.cpp"
        sub_000000014123B050_Log("LootFilterConfiguration", 3, __FILE__, __LINE__, "Failed to find loot filter profile: %s", pName->pData);
    }
    return pProfile;
}
