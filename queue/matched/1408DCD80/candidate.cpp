// 0x00000001408DCD80 thunk adjustor:CD_1408DCD80::sub_00000001408CAE00
struct CA_1408DCD80
{
    virtual void sub_00000001408CAE00();
};
struct CB_1408DCD80
{
    virtual void sub_00000001408CAE00();
};
struct CD_1408DCD80 : CA_1408DCD80, CB_1408DCD80
{
    void sub_00000001408CAE00() override;   // 0x00000001408CAE00
    CD_1408DCD80();
};
CD_1408DCD80::CD_1408DCD80() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

