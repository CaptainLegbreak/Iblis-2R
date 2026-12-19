// 0x000000014094E7A0 thunk adjustor:CD_14094E7A0::sub_00000001409327F0
struct CA_14094E7A0
{
    virtual void sub_00000001409327F0();
};
struct CB_14094E7A0
{
    virtual void sub_00000001409327F0();
};
struct CD_14094E7A0 : CA_14094E7A0, CB_14094E7A0
{
    void sub_00000001409327F0() override;   // 0x00000001409327F0
    CD_14094E7A0();
};
CD_14094E7A0::CD_14094E7A0() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

