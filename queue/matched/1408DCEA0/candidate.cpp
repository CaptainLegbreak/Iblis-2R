// 0x00000001408DCEA0 thunk adjustor:CD_1408DCEA0::sub_00000001408C1050
struct CA_1408DCEA0
{
    virtual void sub_00000001408C1050();
};
struct CB_1408DCEA0
{
    virtual void sub_00000001408C1050();
};
struct CD_1408DCEA0 : CA_1408DCEA0, CB_1408DCEA0
{
    void sub_00000001408C1050() override;   // 0x00000001408C1050
    CD_1408DCEA0();
};
CD_1408DCEA0::CD_1408DCEA0() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

