// 0x0000000140F48C00 thunk adjustor:CD_140F48C00::sub_0000000140F481B0
struct CA_140F48C00
{
    virtual void sub_0000000140F481B0();
    char pad[16];
};
struct CB_140F48C00
{
    virtual void sub_0000000140F481B0();
};
struct CD_140F48C00 : CA_140F48C00, CB_140F48C00
{
    void sub_0000000140F481B0() override;   // 0x0000000140F481B0
    CD_140F48C00();
};
CD_140F48C00::CD_140F48C00() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

