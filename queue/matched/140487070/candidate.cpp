// Uses the current list's selected item (when there is one); in mode 1 it then runs the follow-up with the four
// settings: the first as a flag, the second choosing whether the third gives the count (else 99), the fourth.
struct Selection_14047D860
{
    unsigned long long nIndex;      // 0x00
    bool bValid;                    // 0x08
};
struct ItemRef_14047D860
{
    int nMode;                      // 0x00
    unsigned long long nIndex;      // 0x08
};
extern Selection_14047D860 g_0000000141D26548;   // 0x0000000141D26548
extern Selection_14047D860 g_0000000141D26570;   // 0x0000000141D26570
extern int g_0000000141C814A4;   // 0x0000000141C814A4

struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140193D50();   // 0x0000000140193D50
Setting_0000000140093760* sub_00000001401939E0();   // 0x00000001401939E0
Setting_0000000140093760* sub_0000000140193C30();   // 0x0000000140193C30
Setting_0000000140093760* sub_0000000140193B00();   // 0x0000000140193B00
int sub_00000001407B2D20(Setting_0000000140093760* pSetting);   // 0x00000001407B2D20
// iblis: differs reads the setting's value: the setting is passed straight in and its int result is used here

void sub_000000014047D0A0(int nArg, ItemRef_14047D860 tRef);   // 0x000000014047D0A0

struct Text_140487070
{
    const char* pData;              // 0x00
    unsigned long long nSize;       // 0x08
};

struct Context_140487070
{
    // non-original: noalias, for what the linker saw: the texts are only read.
    __declspec(noalias) void sub_00000001404868B0(int nArg, bool bFlag, int nFourth, int nCount, bool bFirst, Text_140487070* pSecond, Text_140487070* pFirst);   // 0x00000001404868B0
    void Use(int nArg);
};

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_140487070(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// 0x0000000140487070
void Context_140487070::Use(int nArg)
{
    DroppedBuffer_140487070(3);
    const int nMode = g_0000000141C814A4;
    Selection_14047D860& tSelection = nMode != 1 ? g_0000000141D26570 : g_0000000141D26548;
    if (!tSelection.bValid)
        return;
    sub_000000014047D0A0(nArg, ItemRef_14047D860{ nMode != 1, tSelection.nIndex });
    if (g_0000000141C814A4 != 1)
        return;
    Text_140487070 tFirst = { "", 0 };
    Text_140487070 tSecond = { "", 0 };
    const bool bFirst = sub_00000001407B2D20(sub_0000000140193D50()) != 0;
    const int nCount = sub_00000001407B2D20(sub_00000001401939E0()) ? sub_00000001407B2D20(sub_0000000140193C30()) : 99;
    auto nFourth = sub_00000001407B2D20(sub_0000000140193B00());
    sub_00000001404868B0(nArg, true, nFourth, nCount, bFirst, &tSecond, &tFirst);
}
