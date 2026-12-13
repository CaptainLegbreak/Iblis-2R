struct Widget_140161DA0;
void sub_0000000140161DA0(Widget_140161DA0* pWidget);   // 0x0000000140161DA0
void sub_0000000140085E30(char* pThis);   // 0x0000000140085E30
// iblis: differs base destructor, only this is passed

struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};

extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0
extern char g_0000000141F8A0F0[];   // 0x0000000141F8A0F0

// 0x00000001415B0A60
void sub_00000001415B0A60()
{
    sub_0000000140085E30(g_0000000141F8A0F0);
    unsigned long long nCount = 8;
    Slot_00000001415B0A60* pSlot = g_0000000141F8A0E0;
    do
    {
        --pSlot;
        sub_0000000140161DA0((Widget_140161DA0*)pSlot);
    } while (--nCount);
}
