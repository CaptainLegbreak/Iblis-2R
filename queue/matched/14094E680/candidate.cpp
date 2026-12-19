// 0x000000014094E680 thunk adjustor:CD_14094E680::sub_00000001409321E0
struct CA_14094E680
{
    virtual void sub_00000001409321E0();
};
struct CB_14094E680
{
    virtual void sub_00000001409321E0();
};
struct CD_14094E680 : CA_14094E680, CB_14094E680
{
    void sub_00000001409321E0() override;   // 0x00000001409321E0
    CD_14094E680();
};
CD_14094E680::CD_14094E680() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

