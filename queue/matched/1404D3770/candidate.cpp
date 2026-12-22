// Uses the current list's selected item (when there is one); in mode 1 it then runs the follow-up with the four
// settings: the first as a flag, the second choosing whether the third gives the count (else 99), the fourth.
struct Selection_1404C9C90
{
    unsigned long long nIndex;      // 0x00
    bool bValid;                    // 0x08
};
struct ItemRef_1404C9C90
{
    int nMode;                      // 0x00
    unsigned long long nIndex;      // 0x08
};
extern Selection_1404C9C90 g_0000000141E157C8;   // 0x0000000141E157C8
extern Selection_1404C9C90 g_0000000141E157F0;   // 0x0000000141E157F0
extern int g_0000000141D706B0;   // 0x0000000141D706B0
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001401D61B0();   // 0x00000001401D61B0
Setting_00000001400A4060* sub_00000001401D5E40();   // 0x00000001401D5E40
Setting_00000001400A4060* sub_00000001401D6090();   // 0x00000001401D6090
Setting_00000001400A4060* sub_00000001401D5F60();   // 0x00000001401D5F60
int sub_0000000140823E40(Setting_00000001400A4060* pSetting);   // 0x0000000140823E40
// iblis: differs reads the setting's value: the setting is passed straight in and its int result is used here

void sub_00000001404C94D0(int nArg, ItemRef_1404C9C90 tRef);   // 0x00000001404C94D0

struct Text_1404D3770
{
    const char* pData;              // 0x00
    unsigned long long nSize;       // 0x08
};

struct Context_1404D3770
{
    // non-original: noalias, for what the linker saw: the texts are only read.
    __declspec(noalias) void sub_00000001404D2FB0(int nArg, bool bFlag, int nFourth, int nCount, bool bFirst, Text_1404D3770* pSecond, Text_1404D3770* pFirst);   // 0x00000001404D2FB0
    void Use(int nArg);
};

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_1404D3770(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// 0x00000001404D3770
void Context_1404D3770::Use(int nArg)
{
    DroppedBuffer_1404D3770(3);
    const int nMode = g_0000000141D706B0;
    Selection_1404C9C90& tSelection = nMode != 1 ? g_0000000141E157F0 : g_0000000141E157C8;
    if (!tSelection.bValid)
        return;
    sub_00000001404C94D0(nArg, ItemRef_1404C9C90{ nMode != 1, tSelection.nIndex });
    if (g_0000000141D706B0 != 1)
        return;
    Text_1404D3770 tFirst = { g_00000001415F6C40, 0 };
    Text_1404D3770 tSecond = { g_00000001415F6C40, 0 };
    const bool bFirst = sub_0000000140823E40(sub_00000001401D61B0()) != 0;
    const int nCount = sub_0000000140823E40(sub_00000001401D5E40()) ? sub_0000000140823E40(sub_00000001401D6090()) : 99;
    auto nFourth = sub_0000000140823E40(sub_00000001401D5F60());
    sub_00000001404D2FB0(nArg, true, nFourth, nCount, bFirst, &tSecond, &tFirst);
}
