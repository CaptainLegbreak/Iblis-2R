struct Buffer_1402DD070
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
// 0x00000001402DD070
int sub_00000001402DD070(Buffer_1402DD070* pBuffer)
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
