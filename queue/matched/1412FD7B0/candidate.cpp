struct sub_00000001412FD7B0Inner
{
    void Set(int a, bool b);   // 0x00000001412FAE80
};


struct sub_00000001412FD7B0Strc
{
    void* p0;
    sub_00000001412FD7B0Inner tInner;
    void Set(const int& a, const bool& b);
};

// 0x00000001412FD7B0
void sub_00000001412FD7B0Strc::Set(const int& a, const bool& b)
{
    tInner.Set(a, b);
}
