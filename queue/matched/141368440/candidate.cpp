// 0x0000000141368440 thunk adjustor:CD_141368440::sub_0000000141360CC0
struct CA_141368440
{
    virtual void sub_0000000141360CC0();
};
struct CB_141368440
{
    virtual void sub_0000000141360CC0();
};
struct CD_141368440 : CA_141368440, CB_141368440
{
    void sub_0000000141360CC0() override;   // 0x0000000141360CC0
    CD_141368440();
};
CD_141368440::CD_141368440() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

