struct ControllerManager;

struct sub_000000014013B450_Binding
{
    char _unk0x00[0xC];
    int nAction;                                     // +0x0C
    int nPressed;                                    // +0x10
};

ControllerManager* sub_0000000140144640();   // 0x0000000140144640
void sub_00000001401432E0(ControllerManager* pManager, int nAction);   // 0x00000001401432E0

// 0x000000014013B450
bool sub_000000014013B450(sub_000000014013B450_Binding* pBinding)
{
    if (!pBinding->nPressed)
    {
        sub_00000001401432E0(sub_0000000140144640(), pBinding->nAction);
    }

    return true;
}
