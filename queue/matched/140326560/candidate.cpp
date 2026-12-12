struct Buffer_140326560
{
    char pad00[0x8];
    unsigned char* pReadBegin;    // 0x08
    unsigned char* pReadNext;     // 0x10
    unsigned char* pReadEnd;      // 0x18
    unsigned char* pWriteBegin;   // 0x20
    unsigned char* pWriteNext;    // 0x28
    char pad30[0x8];
    char* pStorage;               // 0x38
    unsigned long long nHighMark; // 0x40
};

// Extends the readable area to the highest written position and peeks the next byte, -1 at the end.
// 0x0000000140326560
int sub_0000000140326560(Buffer_140326560* pBuffer)
{
    unsigned long long nWritten = pBuffer->pWriteNext - pBuffer->pWriteBegin;
    if (nWritten > pBuffer->nHighMark)
    {
        pBuffer->pStorage[nWritten] = 0;
        pBuffer->nHighMark = nWritten;
    }
    pBuffer->pReadEnd = pBuffer->pReadBegin + pBuffer->nHighMark;
    if (pBuffer->pReadNext < pBuffer->pReadEnd)
        return *pBuffer->pReadNext;
    return -1;
}
