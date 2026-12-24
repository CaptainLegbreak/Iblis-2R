struct Exception_140A9F040
{
    void* vtbl;
    const char* szWhat;
    const char* sub_0000000140A9F040() const;
};

// 0x0000000140A9F040
const char* Exception_140A9F040::sub_0000000140A9F040() const
{
    return szWhat ? szWhat : "Unknown exception";
}
