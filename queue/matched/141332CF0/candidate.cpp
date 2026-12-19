// 0x0000000141332CF0 thunk adjustor:CD_141332CF0::sub_00000001413321C0
struct CA_141332CF0
{
    virtual void sub_00000001413321C0();
};
struct CB_141332CF0
{
    virtual void sub_00000001413321C0();
};
struct CD_141332CF0 : CA_141332CF0, CB_141332CF0
{
    void sub_00000001413321C0() override;   // 0x00000001413321C0
    CD_141332CF0();
};
CD_141332CF0::CD_141332CF0() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

