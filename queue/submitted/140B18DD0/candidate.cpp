struct Exception_140B18DD0
{
    void* vtbl;
    const char* szWhat;
    const char* sub_0000000140B18DD0() const;
};

// 0x0000000140B18DD0
const char* Exception_140B18DD0::sub_0000000140B18DD0() const
{
    return szWhat ? szWhat : "Unknown exception";
}
