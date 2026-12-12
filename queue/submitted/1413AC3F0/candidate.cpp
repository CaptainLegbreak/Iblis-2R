struct sub_00000001413AC3F0Inner
{
    void Set(void* a, void* b);   // 0x00000001413ABC80
};


struct sub_00000001413AC3F0Strc
{
    void* p0;
    sub_00000001413AC3F0Inner tInner;
    void Set(void* const& a, void* const& b);
};

// 0x00000001413AC3F0
void sub_00000001413AC3F0Strc::Set(void* const& a, void* const& b)
{
    tInner.Set(a, b);
}
