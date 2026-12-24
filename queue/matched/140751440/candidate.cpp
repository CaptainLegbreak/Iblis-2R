struct Exception_140751440
{
    void* vtbl;
    const char* szWhat;
    const char* sub_0000000140751440() const;
};

// 0x0000000140751440
const char* Exception_140751440::sub_0000000140751440() const
{
    return szWhat ? szWhat : "unknown exception";
}
