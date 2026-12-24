extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

void sub_0000000140159430();   // 0x0000000140159430
void sub_000000014015E570(int nValue);   // 0x000000014015E570
void sub_0000000140120330();   // 0x0000000140120330
void sub_0000000140075450();   // 0x0000000140075450

extern int g_0000000141DEBE38;   // 0x0000000141DEBE38
extern unsigned int g_0000000141DEBE30;   // 0x0000000141DEBE30
extern int g_00000001418E5104;   // 0x00000001418E5104
extern int g_0000000141DD238C;   // 0x0000000141DD238C

// In state 7, once 30 seconds have passed since the recorded tick, leaves the state and resets.
// 0x000000014015FD10
int sub_000000014015FD10()
{
    if (g_0000000141DEBE38 == 7)
    {
        if (g_0000000141DEBE30 != -1 && GetTickCount() > g_0000000141DEBE30 + 30000)
        {
            sub_0000000140159430();
            g_0000000141DEBE38 = 0;
            sub_000000014015E570(0);
            sub_0000000140120330();
            g_00000001418E5104 = 0;
            g_0000000141DD238C = 1;
            sub_0000000140075450();
        }
        return 1;
    }
    return 0;
}
