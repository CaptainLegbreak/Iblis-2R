struct Static_140B51AB0
{
    char aData[0x10];
    Static_140B51AB0();
    ~Static_140B51AB0();
};

// Returns the function-local static, built on first use.
// 0x0000000140B51AB0
Static_140B51AB0* sub_0000000140B51AB0()
{
    static Static_140B51AB0 s_tStatic;
    return &s_tStatic;
}
