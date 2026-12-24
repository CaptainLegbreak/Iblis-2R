struct Part_1406542D0
{
    virtual void Slot0();
    virtual void Reset();
};

struct Screen_1406542D0
{
    char _pad000[0xA0];
    bool bActive;                   // 0xA0
    char _pad0A1[0x100 - 0xA1];
    Part_1406542D0 tFirst;          // 0x100
    char _pad108[0x330 - 0x108];
    Part_1406542D0 tSecond;         // 0x330

    void sub_00000001406555E0(int nArg);   // 0x00000001406555E0
    void sub_00000001406542D0();
};

// 0x00000001406542D0
void Screen_1406542D0::sub_00000001406542D0()
{
    tFirst.Reset();
    tSecond.Reset();
    bActive = false;
    sub_00000001406555E0(0);
}
