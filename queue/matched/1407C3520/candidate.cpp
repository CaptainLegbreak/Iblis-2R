struct String_1407C3520
{
    union { char szBuf[16]; char* pPtr; };
    unsigned long long nSize;
    unsigned long long nCapacity;
    char* sub_00000001407C3520(unsigned long long nIndex);
};

// 0x00000001407C3520
char* String_1407C3520::sub_00000001407C3520(unsigned long long nIndex)
{
    return (nCapacity >= 16 ? pPtr : szBuf) + nIndex;
}
