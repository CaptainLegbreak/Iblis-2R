struct sub_00000001413B2880Strc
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

// 0x00000001413B2880
const char* sub_00000001413B2880(sub_00000001413B2880Strc* p)
{
    return p->nCapacity < 0x10 ? p->szBuf : p->pPtr;
}
