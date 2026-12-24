struct Event_00000001406193F0
{
    unsigned char aUnknown00[0x10];
    int nKey;                           // 0x10
};

struct Component_0000000140C772C0
{
    unsigned char aUnknown000[0x560];
    int nStep;                          // 0x560
    unsigned char aUnknown564[0x5C8 - 0x564];
    bool bAlternate;                    // 0x5C8
};

void sub_0000000140619690(Component_0000000140C772C0* pComponent, float fDelta);   // 0x0000000140619690

// Steps the widget back or forward by its step size when the key is the decrease or increase key (which pair depends
// on the widget's alternate mode); returns whether the key was handled.
// 0x00000001406193F0
bool sub_00000001406193F0(Component_0000000140C772C0* pWidget, Event_00000001406193F0* pEvent)
{
    if (pEvent->nKey == (pWidget->bAlternate ? 0x11 : 0xF))
    {
        sub_0000000140619690(pWidget, (float)-pWidget->nStep);
        return true;
    }
    if (pEvent->nKey == (pWidget->bAlternate ? 0x12 : 0x10))
    {
        sub_0000000140619690(pWidget, (float)pWidget->nStep);
        return true;
    }
    return false;
}
