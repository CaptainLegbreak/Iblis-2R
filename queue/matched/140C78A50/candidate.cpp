unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140099670();   // 0x0000000140099670
Setting_0000000140093760* sub_00000001400997A0();   // 0x00000001400997A0
int sub_00000001407B2D20(void* pSetting);   // 0x00000001407B2D20
// iblis: differs this caller tests the returned int
void sub_00000001407B3040(void* pObject, int nValue);   // 0x00000001407B3040
// iblis: differs this call passes a full 32-bit value and the callee saves EDX as a dword
bool sub_000000014075B530(int nValue);   // 0x000000014075B530

struct Panel_140C78A50
{
    char aUnknown000[0x558];
    int nKind;                              // 0x558
};
struct Focus_140C78A50
{
    char aUnknown000[0x178];
    Panel_140C78A50* pUnderMouse;           // 0x178
};
struct UI
{
    char aUnknown000[0xB8];
    bool pending;                           // 0x0B8
    char aUnknown0B9[0xD0 - 0xB9];
    Focus_140C78A50* group;                 // 0x0D0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
struct Message_140C78A50
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
};
void* sub_0000000140604180(void* pThis, unsigned long long* pTypeId);   // 0x0000000140604180

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

// A left click on the panel under the mouse flips its setting (one of two, by the panel's kind), then the message goes on.
// 0x0000000140C78A50
void sub_0000000140C78A50(Panel_140C78A50* pPanel, Message_140C78A50* pMessage)
{
    if (pMessage->nTarget == HashName("InputMessage") && pMessage->nEvent == HashName("LeftMouseButtonDown")
        && g_0000000141E076A8->group->pUnderMouse == pPanel)
    {
        Setting_0000000140093760* pTo;
        int nState;
        if (pPanel->nKind == 0)
        {
            pTo = sub_0000000140099670();
            nState = sub_00000001407B2D20(sub_0000000140099670());
            sub_00000001407B3040(pTo, !nState);
        }
        else if (pPanel->nKind == 1)
        {
            pTo = sub_00000001400997A0();
            nState = sub_00000001407B2D20(sub_00000001400997A0());
            sub_00000001407B3040(pTo, !nState);
        }
        sub_000000014075B530(1);
        if (g_0000000141E076A8)
            g_0000000141E076A8->pending = true;
    }
    sub_0000000140604180(pPanel, &pMessage->nTarget);
}
