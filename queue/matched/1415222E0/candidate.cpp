struct Widget_140135B60;
void sub_0000000140135B60(Widget_140135B60* pWidget);   // 0x0000000140135B60
void Member_14006EFD0(char* pThis);   // 0x0000000140077120
// iblis: differs base destructor, only this is passed

struct Slot_00000001415222E0
{
    char aData[0x1C8];
};

extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0
extern char g_0000000141E9ACE0[];   // 0x0000000141E9ACE0

// 0x00000001415222E0
void sub_00000001415222E0()
{
    Member_14006EFD0(g_0000000141E9ACE0);
    unsigned long long nCount = 8;
    Slot_00000001415222E0* pSlot = g_0000000141E9ACD0;
    do
    {
        --pSlot;
        sub_0000000140135B60((Widget_140135B60*)pSlot);
    } while (--nCount);
}
