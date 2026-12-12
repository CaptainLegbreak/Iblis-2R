struct Layout_1400DD500 { unsigned long long nSize; unsigned long long nAlign; bool bValid; };
struct Type_1400DD500
{
    Layout_1400DD500 sub_00000001400DD500() const;
};

// 0x00000001400DD500
Layout_1400DD500 Type_1400DD500::sub_00000001400DD500() const
{
    Layout_1400DD500 layout;
    layout.nSize = 0x20;
    layout.nAlign = 8;
    layout.bValid = true;
    return layout;
}
