// 0x0000000140F1CC00 thunk adjustor:CD_140F1CC00::sub_0000000140F1BC90
struct CA_140F1CC00
{
    virtual void sub_0000000140F1BC90();
    char pad[16];
};
struct CB_140F1CC00
{
    virtual void sub_0000000140F1BC90();
};
struct CD_140F1CC00 : CA_140F1CC00, CB_140F1CC00
{
    void sub_0000000140F1BC90() override;   // 0x0000000140F1BC90
    CD_140F1CC00();
};
CD_140F1CC00::CD_140F1CC00() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

