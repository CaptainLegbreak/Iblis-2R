// Fog save file (D2R-only): returns the 8-byte value at +0x60 (the one 0x140A1E210 stores) by value. A member
// function, so the result goes through the hidden return pointer.

struct sub_0000000140A1E010_Value
{
    void* pValue;
};

struct sub_0000000140A1E010_SaveFile
{
    char _unk0x00[0x60];
    sub_0000000140A1E010_Value tField60;             // +0x60

    sub_0000000140A1E010_Value sub_0000000140A1E010() const;
};

// 0x0000000140A1E010
sub_0000000140A1E010_Value sub_0000000140A1E010_SaveFile::sub_0000000140A1E010() const
{
    return tField60;
}
