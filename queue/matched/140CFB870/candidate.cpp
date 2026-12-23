unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400AA240();   // 0x00000001400AA240
Setting_00000001400A4060* sub_00000001400AA370();   // 0x00000001400AA370
int sub_0000000140823E40(void* pSetting);   // 0x0000000140823E40
// iblis: differs this caller tests the returned int
void sub_0000000140824160(void* pObject, int nValue);   // 0x0000000140824160
// iblis: differs this call passes a full 32-bit value and the callee saves EDX as a dword
bool sub_00000001407CC450(int nValue);   // 0x00000001407CC450

struct Panel_140CFB870
{
    char aUnknown000[0x558];
    int nKind;                              // 0x558
};
struct Focus_140CFB870
{
    char aUnknown000[0x178];
    Panel_140CFB870* pUnderMouse;           // 0x178
};
struct UI
{
    char aUnknown000[0xB8];
    bool pending;                           // 0x0B8
    char aUnknown0B9[0xD0 - 0xB9];
    Focus_140CFB870* group;                 // 0x0D0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
struct Message_140CFB870
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
};
void* sub_0000000140673A30(void* pThis, unsigned long long* pTypeId);   // 0x0000000140673A30

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

// A left click on the panel under the mouse flips its setting (one of two, by the panel's kind), then the message goes on.
// 0x0000000140CFB870
void sub_0000000140CFB870(Panel_140CFB870* pPanel, Message_140CFB870* pMessage)
{
    if (pMessage->nTarget == HashName("InputMessage") && pMessage->nEvent == HashName("LeftMouseButtonDown")
        && g_0000000141EF6910->group->pUnderMouse == pPanel)
    {
        Setting_00000001400A4060* pTo;
        int nState;
        if (pPanel->nKind == 0)
        {
            pTo = sub_00000001400AA240();
            nState = sub_0000000140823E40(sub_00000001400AA240());
            sub_0000000140824160(pTo, !nState);
        }
        else if (pPanel->nKind == 1)
        {
            pTo = sub_00000001400AA370();
            nState = sub_0000000140823E40(sub_00000001400AA370());
            sub_0000000140824160(pTo, !nState);
        }
        sub_00000001407CC450(1);
        if (g_0000000141EF6910)
            g_0000000141EF6910->pending = true;
    }
    sub_0000000140673A30(pPanel, &pMessage->nTarget);
}
