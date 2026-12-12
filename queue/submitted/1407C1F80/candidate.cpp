struct Exception_1407C1F80
{
    void* vtbl;
    const char* szWhat;
    const char* sub_00000001407C1F80() const;
};

// 0x00000001407C1F80
const char* Exception_1407C1F80::sub_00000001407C1F80() const
{
    return szWhat ? szWhat : "unknown exception";
}
