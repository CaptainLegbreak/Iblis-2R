// Auto gold BVT step (0x140266820), D2Client
// D2R-only (BVT tests for auto gold pickup): turns the Auto Gold setting off and runs the console command
// "goto 3". The command string is the growable blz string (0x100-byte inline buffer, named LootFilterString in the tree).

struct D2SettingStrc;

struct LootFilterString
{
    char* pData;                                       // +0x00
    unsigned long long nLength;                        // +0x08
    unsigned long long nCapacity;                      // +0x10
    void* aBuffer[0x20];                               // +0x18, the inline characters
};

D2SettingStrc* sub_00000001400E02B0();   // 0x00000001400E02B0
void sub_0000000140D2EC90(D2SettingStrc* pSetting, int nValue);   // 0x0000000140D2EC90
void sub_0000000140076210_Reserve(LootFilterString* pString, unsigned long long nCapacity);   // 0x0000000140076210
void sub_0000000140092400(LootFilterString* pCommand);   // 0x0000000140092400
// iblis: differs the definition takes a BlzString by value (passed by address, destroyed by the callee); built in place here, as queue/matched/14026DA60 does: a by-value argument from an inline builder is copied (309 B)

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

// 0x0000000140266820
void sub_0000000140266820_AutoGoldOff()
{
    D2SettingStrc* pSetting = sub_00000001400E02B0();
    sub_0000000140D2EC90(pSetting, 0);

    LootFilterString tCommand;
    tCommand.pData = reinterpret_cast<char*>(tCommand.aBuffer);
    tCommand.nLength = 0;
    tCommand.nCapacity = 0x80000000000000FF;
    reinterpret_cast<char*>(tCommand.aBuffer)[0] = '\0';
    sub_0000000140076210_Reserve(&tCommand, 6);
    memcpy(tCommand.pData, "goto 3", 6);
    tCommand.pData[6] = '\0';
    tCommand.nLength = 6;
    sub_0000000140092400(&tCommand);
}
