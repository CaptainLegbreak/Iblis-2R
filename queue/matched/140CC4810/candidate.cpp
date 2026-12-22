struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

struct Panel_140CFE5D0;
struct Setting_00000001400A4060;
// Binds a named option of the source to the panel.
void sub_0000000140D10360(Panel_140CFE5D0* pPanel, unsigned long long nKey, Setting_00000001400A4060* pSource, String_140088E90* pName);   // 0x0000000140D10360
void sub_0000000140D0FBB0(void* pPanel);   // 0x0000000140D0FBB0
struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001401D5E40();   // 0x00000001401D5E40
Setting_00000001400A4060* sub_00000001401D5F60();   // 0x00000001401D5F60
Setting_00000001400A4060* sub_00000001401D6090();   // 0x00000001401D6090
Setting_00000001400A4060* sub_00000001401D61B0();   // 0x00000001401D61B0
Setting_00000001400A4060* sub_00000001401D63F0();   // 0x00000001401D63F0
Setting_00000001400A4060* sub_00000001401D6510();   // 0x00000001401D6510
Setting_00000001400A4060* sub_00000001401D62D0();   // 0x00000001401D62D0

// Binds the panel to its options (LevelDifferenceEnabled, MaxPlayers, MaxLevelDifference, DesecratedZonesEnabled, WideItemDropEnabled, AllowBnetFriendsJoin, OfflineDesecratedZonesEnabled), then refreshes it.
// "MaxPlayers"
extern const char g_000000014178BB88[];   // 0x000000014178BB88

// 0x0000000140CC4810
void sub_0000000140CC4810(Panel_140CFE5D0* pPanel)
{
    {
        String_140088E90 tName;
        sub_000000014005CDA0((String_140035890*)&tName, "LevelDifferenceEnabled", 22);
        Setting_00000001400A4060* pSource = sub_00000001401D5E40();
        unsigned long long nKey = sub_00000001400649B0("etLevelDifferenceEnabled", 0xaf640e4c86024182ull);
        sub_0000000140D10360(pPanel, nKey, pSource, &tName);
        if (!tName.bLocal)
        {
            char* pData = tName.pData;
            sub_0000000140BB4BD0()->Free(pData);
        }
    }
    {
        String_140088E90 tName;
        sub_000000014005CDA0((String_140035890*)&tName, g_000000014178BB88, g_000000014178BB88[0] ? 10 : 0);
        Setting_00000001400A4060* pSource = sub_00000001401D5F60();
        unsigned long long nKey = sub_00000001400649B0("etMaxPlayers", 0xaf640e4c86024182ull);
        sub_0000000140D10360(pPanel, nKey, pSource, &tName);
        if (!tName.bLocal)
        {
            char* pData = tName.pData;
            sub_0000000140BB4BD0()->Free(pData);
        }
    }
    {
        String_140088E90 tName;
        sub_000000014005CDA0((String_140035890*)&tName, "MaxLevelDifference", 18);
        Setting_00000001400A4060* pSource = sub_00000001401D6090();
        unsigned long long nKey = sub_00000001400649B0("etMaxLevelDifference", 0xaf640e4c86024182ull);
        sub_0000000140D10360(pPanel, nKey, pSource, &tName);
        if (!tName.bLocal)
        {
            char* pData = tName.pData;
            sub_0000000140BB4BD0()->Free(pData);
        }
    }
    {
        String_140088E90 tName;
        sub_000000014005CDA0((String_140035890*)&tName, "DesecratedZonesEnabled", 22);
        Setting_00000001400A4060* pSource = sub_00000001401D61B0();
        unsigned long long nKey = sub_00000001400649B0("etDesecratedZonesEnabled", 0xaf640e4c86024182ull);
        sub_0000000140D10360(pPanel, nKey, pSource, &tName);
        if (!tName.bLocal)
        {
            char* pData = tName.pData;
            sub_0000000140BB4BD0()->Free(pData);
        }
    }
    {
        String_140088E90 tName;
        sub_000000014005CDA0((String_140035890*)&tName, "WideItemDropEnabled", 19);
        Setting_00000001400A4060* pSource = sub_00000001401D63F0();
        unsigned long long nKey = sub_00000001400649B0("etWideItemDropEnabled", 0xaf640e4c86024182ull);
        sub_0000000140D10360(pPanel, nKey, pSource, &tName);
        if (!tName.bLocal)
        {
            char* pData = tName.pData;
            sub_0000000140BB4BD0()->Free(pData);
        }
    }
    {
        String_140088E90 tName;
        sub_000000014005CDA0((String_140035890*)&tName, "AllowBnetFriendsJoin", 20);
        Setting_00000001400A4060* pSource = sub_00000001401D6510();
        unsigned long long nKey = sub_00000001400649B0("etAllowBnetFriendsJoin", 0xaf640e4c86024182ull);
        sub_0000000140D10360(pPanel, nKey, pSource, &tName);
        if (!tName.bLocal)
        {
            char* pData = tName.pData;
            sub_0000000140BB4BD0()->Free(pData);
        }
    }
    {
        String_140088E90 tName;
        sub_000000014005CDA0((String_140035890*)&tName, "OfflineDesecratedZonesEnabled", 29);
        Setting_00000001400A4060* pSource = sub_00000001401D62D0();
        unsigned long long nKey = sub_00000001400649B0("etOfflineDesecratedZonesEnabled", 0xaf640e4c86024182ull);
        sub_0000000140D10360(pPanel, nKey, pSource, &tName);
        if (!tName.bLocal)
        {
            char* pData = tName.pData;
            sub_0000000140BB4BD0()->Free(pData);
        }
    }
    sub_0000000140D0FBB0(pPanel);
}
