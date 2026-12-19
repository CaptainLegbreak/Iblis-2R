// 0x000000014094E7D0 thunk adjustor:CD_14094E7D0::sub_00000001409328C0
struct CA_14094E7D0
{
    virtual void sub_00000001409328C0();
};
struct CB_14094E7D0
{
    virtual void sub_00000001409328C0();
};
struct CD_14094E7D0 : CA_14094E7D0, CB_14094E7D0
{
    void sub_00000001409328C0() override;   // 0x00000001409328C0
    CD_14094E7D0();
};
CD_14094E7D0::CD_14094E7D0() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

