struct sub_000000014131D590Inner
{
    void Write(void* a, void* b);   // 0x000000014131CE20
};


struct sub_000000014131D590Strc
{
    void* p0;
    sub_000000014131D590Inner tInner;
    void Write(void* const& a, void* const& b);
};

// 0x000000014131D590
void sub_000000014131D590Strc::Write(void* const& a, void* const& b)
{
    tInner.Write(a, b);
}
