struct Layout_140BF00B0 { unsigned long long nSize; unsigned long long nAlign; bool bValid; };
struct Type_140BF00B0
{
    Layout_140BF00B0 sub_0000000140BF00B0() const;
};

// 0x0000000140BF00B0
Layout_140BF00B0 Type_140BF00B0::sub_0000000140BF00B0() const
{
    Layout_140BF00B0 layout;
    layout.nSize = 0x80;
    layout.nAlign = 8;
    layout.bValid = true;
    return layout;
}
