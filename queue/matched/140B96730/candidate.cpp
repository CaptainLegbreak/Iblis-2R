int sub_0000000140B80660(void* pStream, const void* pData, unsigned long long nSize); // 0x0000000140B80660

struct Writer_140B96730
{
    void* pStream;     // 0x00
    bool bError;       // 0x08
};

// Writes one character; on failure marks the writer and returns -1.
// 0x0000000140B96730
int sub_0000000140B96730(char ch, Writer_140B96730* pWriter)
{
    char chOut = ch;
    if (sub_0000000140B80660(pWriter->pStream, &chOut, 1))
    {
        pWriter->bError = true;
        return -1;
    }
    return (unsigned char)chOut;
}
