// 0x00000001408DCE10 thunk adjustor:CD_1408DCE10::sub_00000001408C09E0
struct CA_1408DCE10
{
    virtual void sub_00000001408C09E0();
};
struct CB_1408DCE10
{
    virtual void sub_00000001408C09E0();
};
struct CD_1408DCE10 : CA_1408DCE10, CB_1408DCE10
{
    void sub_00000001408C09E0() override;   // 0x00000001408C09E0
    CD_1408DCE10();
};
CD_1408DCE10::CD_1408DCE10() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

