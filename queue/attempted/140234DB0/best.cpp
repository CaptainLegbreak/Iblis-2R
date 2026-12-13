struct Holder140234DB0
{
    void* pValue;
    Holder140234DB0() : pValue(0) {}
    ~Holder140234DB0();
};

// Gives the shared holder, made empty on first use.
// 0x0000000140234DB0
Holder140234DB0* sub_0000000140234DB0()
{
    static Holder140234DB0 s_Holder;
    return &s_Holder;
}
