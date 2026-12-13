struct Static_140C062C0
{
    char aData[0x10];
    Static_140C062C0();
    ~Static_140C062C0();
};

// Returns the function-local static, built on first use.
// 0x0000000140C062C0
Static_140C062C0* sub_0000000140C062C0()
{
    static Static_140C062C0 s_tStatic;
    return &s_tStatic;
}
