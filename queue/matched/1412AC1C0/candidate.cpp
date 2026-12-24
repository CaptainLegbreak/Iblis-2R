// 0x00000001412AC1C0 thunk adjustor:CD_1412AC1C0::sub_00000001412AB690
struct CA_1412AC1C0
{
    virtual void sub_00000001412AB690();
};
struct CB_1412AC1C0
{
    virtual void sub_00000001412AB690();
};
struct CD_1412AC1C0 : CA_1412AC1C0, CB_1412AC1C0
{
    void sub_00000001412AB690() override;   // 0x00000001412AB690
    CD_1412AC1C0();
};
CD_1412AC1C0::CD_1412AC1C0() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

