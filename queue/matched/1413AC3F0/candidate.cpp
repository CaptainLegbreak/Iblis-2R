struct sub_00000001413AC3F0Inner
{
    void Write(void* a, void* b);   // 0x00000001413ABC80
};


struct sub_00000001413AC3F0Strc
{
    void* p0;
    sub_00000001413AC3F0Inner tInner;
    void Write(void* const& a, void* const& b);
};

// 0x00000001413AC3F0
void sub_00000001413AC3F0Strc::Write(void* const& a, void* const& b)
{
    tInner.Write(a, b);
}
