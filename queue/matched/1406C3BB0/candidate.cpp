struct Part_1406C3BB0
{
    virtual void Slot0();
    virtual void Reset();
};

struct Screen_1406C3BB0
{
    char _pad000[0xA0];
    bool bActive;                   // 0xA0
    char _pad0A1[0x100 - 0xA1];
    Part_1406C3BB0 tFirst;          // 0x100
    char _pad108[0x330 - 0x108];
    Part_1406C3BB0 tSecond;         // 0x330

    void sub_00000001406C4EC0(int nArg);   // 0x00000001406C4EC0
    void sub_00000001406C3BB0();
};

// 0x00000001406C3BB0
void Screen_1406C3BB0::sub_00000001406C3BB0()
{
    tFirst.Reset();
    tSecond.Reset();
    bActive = false;
    sub_00000001406C4EC0(0);
}
