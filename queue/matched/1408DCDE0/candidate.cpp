// 0x00000001408DCDE0 thunk adjustor:CD_1408DCDE0::sub_00000001408C01F0
struct CA_1408DCDE0
{
    virtual void sub_00000001408C01F0();
};
struct CB_1408DCDE0
{
    virtual void sub_00000001408C01F0();
};
struct CD_1408DCDE0 : CA_1408DCDE0, CB_1408DCDE0
{
    void sub_00000001408C01F0() override;   // 0x00000001408C01F0
    CD_1408DCDE0();
};
CD_1408DCDE0::CD_1408DCDE0() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

