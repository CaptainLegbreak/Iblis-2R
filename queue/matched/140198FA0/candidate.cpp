extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

void sub_0000000140190110();   // 0x0000000140190110
void sub_0000000140195360(int nValue);   // 0x0000000140195360
void sub_0000000140145E20();   // 0x0000000140145E20
void sub_0000000140081900();   // 0x0000000140081900

extern int g_0000000141EDB0A0;   // 0x0000000141EDB0A0
extern unsigned int g_0000000141EDB098;   // 0x0000000141EDB098
extern int g_00000001419D40E4;   // 0x00000001419D40E4
extern int g_0000000141EC1664;   // 0x0000000141EC1664

// In state 7, once 30 seconds have passed since the recorded tick, leaves the state and resets.
// 0x0000000140198FA0
int sub_0000000140198FA0()
{
    if (g_0000000141EDB0A0 == 7)
    {
        if (g_0000000141EDB098 != -1 && GetTickCount() > g_0000000141EDB098 + 30000)
        {
            sub_0000000140190110();
            g_0000000141EDB0A0 = 0;
            sub_0000000140195360(0);
            sub_0000000140145E20();
            g_00000001419D40E4 = 0;
            g_0000000141EC1664 = 1;
            sub_0000000140081900();
        }
        return 1;
    }
    return 0;
}
