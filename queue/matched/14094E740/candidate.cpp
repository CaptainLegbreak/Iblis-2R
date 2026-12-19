// 0x000000014094E740 thunk adjustor:CD_14094E740::sub_0000000140932250
struct CA_14094E740
{
    virtual void sub_0000000140932250();
};
struct CB_14094E740
{
    virtual void sub_0000000140932250();
};
struct CD_14094E740 : CA_14094E740, CB_14094E740
{
    void sub_0000000140932250() override;   // 0x0000000140932250
    CD_14094E740();
};
CD_14094E740::CD_14094E740() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

