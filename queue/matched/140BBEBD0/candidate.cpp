// 0x0000000140BBEBD0 thunk adjustor:CD_140BBEBD0::sub_0000000140BBE0C0
struct CA_140BBEBD0
{
    virtual void sub_0000000140BBE0C0();
    char pad[8];
};
struct CB_140BBEBD0
{
    virtual void sub_0000000140BBE0C0();
};
struct CD_140BBEBD0 : CA_140BBEBD0, CB_140BBEBD0
{
    void sub_0000000140BBE0C0() override;   // 0x0000000140BBE0C0
    CD_140BBEBD0();
};
CD_140BBEBD0::CD_140BBEBD0() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

