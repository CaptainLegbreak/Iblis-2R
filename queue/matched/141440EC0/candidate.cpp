struct sub_0000000141440EC0Strc
{
    char pad0[0x10];
    union
    {
        char szBuf[0x10];
        char* pPtr;
    };
    unsigned long long nSize;
    unsigned long long nCapacity;
};

// 0x0000000141440EC0
const char* sub_0000000141440EC0(sub_0000000141440EC0Strc* p)
{
    return p->nCapacity < 0x10 ? p->szBuf : p->pPtr;
}
