// 0x000000014094E6E0 thunk adjustor:CD_14094E6E0::sub_000000014093CA60
struct CA_14094E6E0
{
    virtual void sub_000000014093CA60();
};
struct CB_14094E6E0
{
    virtual void sub_000000014093CA60();
};
struct CD_14094E6E0 : CA_14094E6E0, CB_14094E6E0
{
    void sub_000000014093CA60() override;   // 0x000000014093CA60
    CD_14094E6E0();
};
CD_14094E6E0::CD_14094E6E0() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

