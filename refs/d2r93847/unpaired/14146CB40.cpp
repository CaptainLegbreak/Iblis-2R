// D2R-only (Chronicle): whether the Chronicle rewards panel exists and is active. Written from the disassembly.

struct D2WidgetStrc
{
    char _unk0x00[0x50];
    bool bActive;                                      // +0x50
    bool bVisible;                                     // +0x51
};

D2WidgetStrc* sub_0000000140846170(const char* szName);   // 0x0000000140846170
// iblis: differs the result is tested as a pointer (test rax,rax) and dereferenced at +0x50; its definition says int(void*), as do 1402D3320 (D2WidgetStrc*(const char*)) and 14024B320

// 0x000000014146CB40
bool sub_000000014146CB40()
{
    D2WidgetStrc* pPanel = sub_0000000140846170("ChronicleRewardsPanel");
    return pPanel && pPanel->bActive;
}
