struct Table_140166900
{
    char pad0[0x30];
};

void sub_0000000140166900(Table_140166900* pTable);   // 0x0000000140166900
void Member_140079D20(char* pThis);   // 0x0000000140085E30
// iblis: differs base destructor, only this is passed

struct Widget_140161DA0
{
    char pad0[0x40];
    Table_140166900 tFirst;    // 0x40
    char pad70[0x78 - 0x70];
    Table_140166900 tSecond;   // 0x78
    Table_140166900 tThird;    // 0xA8
    Table_140166900 tFourth;   // 0xD8
    bool bActive;           // 0x108
};

// 0x0000000140161DA0
void sub_0000000140161DA0(Widget_140161DA0* pWidget)
{
    pWidget->bActive = false;
    sub_0000000140166900(&pWidget->tFourth);
    sub_0000000140166900(&pWidget->tThird);
    sub_0000000140166900(&pWidget->tSecond);
    sub_0000000140166900(&pWidget->tFirst);
    Member_140079D20((char*)pWidget);
}
