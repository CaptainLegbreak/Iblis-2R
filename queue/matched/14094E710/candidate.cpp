// 0x000000014094E710 thunk adjustor:CD_14094E710::sub_0000000140931A60
struct CA_14094E710
{
    virtual void sub_0000000140931A60();
};
struct CB_14094E710
{
    virtual void sub_0000000140931A60();
};
struct CD_14094E710 : CA_14094E710, CB_14094E710
{
    void sub_0000000140931A60() override;   // 0x0000000140931A60
    CD_14094E710();
};
CD_14094E710::CD_14094E710() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

