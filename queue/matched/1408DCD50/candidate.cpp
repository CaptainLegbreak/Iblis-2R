// 0x00000001408DCD50 thunk adjustor:CD_1408DCD50::sub_00000001408C0970
struct CA_1408DCD50
{
    virtual void sub_00000001408C0970();
};
struct CB_1408DCD50
{
    virtual void sub_00000001408C0970();
};
struct CD_1408DCD50 : CA_1408DCD50, CB_1408DCD50
{
    void sub_00000001408C0970() override;   // 0x00000001408C0970
    CD_1408DCD50();
};
CD_1408DCD50::CD_1408DCD50() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

