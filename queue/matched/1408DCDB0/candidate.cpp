// 0x00000001408DCDB0 thunk adjustor:CD_1408DCDB0::sub_00000001408CB1F0
struct CA_1408DCDB0
{
    virtual void sub_00000001408CB1F0();
};
struct CB_1408DCDB0
{
    virtual void sub_00000001408CB1F0();
};
struct CD_1408DCDB0 : CA_1408DCDB0, CB_1408DCDB0
{
    void sub_00000001408CB1F0() override;   // 0x00000001408CB1F0
    CD_1408DCDB0();
};
CD_1408DCDB0::CD_1408DCDB0() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

