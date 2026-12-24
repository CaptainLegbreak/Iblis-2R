// 0x00000001408DCE70 thunk adjustor:CD_1408DCE70::sub_00000001408C0F80
struct CA_1408DCE70
{
    virtual void sub_00000001408C0F80();
};
struct CB_1408DCE70
{
    virtual void sub_00000001408C0F80();
};
struct CD_1408DCE70 : CA_1408DCE70, CB_1408DCE70
{
    void sub_00000001408C0F80() override;   // 0x00000001408C0F80
    CD_1408DCE70();
};
CD_1408DCE70::CD_1408DCE70() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

