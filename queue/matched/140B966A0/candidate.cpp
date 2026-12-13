// Appends one character to a bounded output buffer: the character, or -1 when the buffer is full.

struct sub_0000000140B966A0_Buffer
{
    char* pWrite;                                    // +0x00
    unsigned long long nCount;                       // +0x08
    unsigned long long nCapacity;                    // +0x10
};

// 0x0000000140B966A0
int sub_0000000140B966A0(char c, sub_0000000140B966A0_Buffer* pBuffer)
{
    if (pBuffer->nCount < pBuffer->nCapacity)
    {
        *pBuffer->pWrite = c;
        ++pBuffer->pWrite;
        ++pBuffer->nCount;
        return (unsigned char)c;
    }
    return -1;
}
