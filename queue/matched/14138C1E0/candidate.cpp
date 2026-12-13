struct sub_000000014138C1E0Inner
{
    void Set(int a, bool b);   // 0x00000001413898B0
};


struct sub_000000014138C1E0Strc
{
    void* p0;
    sub_000000014138C1E0Inner tInner;
    void Set(const int& a, const bool& b);
};

// 0x000000014138C1E0
void sub_000000014138C1E0Strc::Set(const int& a, const bool& b)
{
    tInner.Set(a, b);
}
