struct Layout_1400C5CF0 { unsigned long long nSize; unsigned long long nAlign; bool bValid; };
struct Type_1400C5CF0
{
    Layout_1400C5CF0 sub_00000001400C5CF0() const;
};

// 0x00000001400C5CF0
Layout_1400C5CF0 Type_1400C5CF0::sub_00000001400C5CF0() const
{
    Layout_1400C5CF0 layout;
    layout.nSize = 0x20;
    layout.nAlign = 8;
    layout.bValid = true;
    return layout;
}
