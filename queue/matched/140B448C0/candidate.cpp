// 0x0000000140B448C0 thunk adjustor:CD_140B448C0::sub_0000000140B43DB0
struct CA_140B448C0
{
    virtual void sub_0000000140B43DB0();
    char pad[8];
};
struct CB_140B448C0
{
    virtual void sub_0000000140B43DB0();
};
struct CD_140B448C0 : CA_140B448C0, CB_140B448C0
{
    void sub_0000000140B43DB0() override;   // 0x0000000140B43DB0
    CD_140B448C0();
};
CD_140B448C0::CD_140B448C0() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

