// 0x000000014094E6B0 thunk adjustor:CD_14094E6B0::sub_000000014093C670
struct CA_14094E6B0
{
    virtual void sub_000000014093C670();
};
struct CB_14094E6B0
{
    virtual void sub_000000014093C670();
};
struct CD_14094E6B0 : CA_14094E6B0, CB_14094E6B0
{
    void sub_000000014093C670() override;   // 0x000000014093C670
    CD_14094E6B0();
};
CD_14094E6B0::CD_14094E6B0() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

