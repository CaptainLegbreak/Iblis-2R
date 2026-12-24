struct Table_140138420
{
    char pad0[0x30];
};

void sub_0000000140138420(Table_140138420* pTable);   // 0x0000000140138420
void Member_14006EFD0(char* pThis);   // 0x0000000140077120
// iblis: differs base destructor, only this is passed

struct Widget_140135B60
{
    char pad0[0x40];
    Table_140138420 tFirst;    // 0x40
    char pad70[0x78 - 0x70];
    Table_140138420 tSecond;   // 0x78
    Table_140138420 tThird;    // 0xA8
    Table_140138420 tFourth;   // 0xD8
    bool bActive;           // 0x108
};

// 0x0000000140135B60
void sub_0000000140135B60(Widget_140135B60* pWidget)
{
    pWidget->bActive = false;
    sub_0000000140138420(&pWidget->tFourth);
    sub_0000000140138420(&pWidget->tThird);
    sub_0000000140138420(&pWidget->tSecond);
    sub_0000000140138420(&pWidget->tFirst);
    Member_14006EFD0((char*)pWidget);
}
