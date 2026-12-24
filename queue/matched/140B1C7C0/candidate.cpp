int sub_0000000140B066F0(void* pStream, const void* pData, unsigned long long nSize); // 0x0000000140B066F0

struct Writer_140B1C7C0
{
    void* pStream;     // 0x00
    bool bError;       // 0x08
};

// Writes one character; on failure marks the writer and returns -1.
// 0x0000000140B1C7C0
int sub_0000000140B1C7C0(char ch, Writer_140B1C7C0* pWriter)
{
    char chOut = ch;
    if (sub_0000000140B066F0(pWriter->pStream, &chOut, 1))
    {
        pWriter->bError = true;
        return -1;
    }
    return (unsigned char)chOut;
}
