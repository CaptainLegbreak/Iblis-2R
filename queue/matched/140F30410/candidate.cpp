// 0x0000000140F30410 thunk adjustor:CD_140F30410::sub_0000000140F2F430
struct CA_140F30410
{
    virtual void sub_0000000140F2F430();
    char pad[16];
};
struct CB_140F30410
{
    virtual void sub_0000000140F2F430();
};
struct CD_140F30410 : CA_140F30410, CB_140F30410
{
    void sub_0000000140F2F430() override;   // 0x0000000140F2F430
    CD_140F30410();
};
CD_140F30410::CD_140F30410() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

