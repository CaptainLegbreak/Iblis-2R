extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);

struct ByteVector_1414B6460
{
    char* pBegin;
    char* pEnd;
    char* pCapacity;
};

void sub_0000000141442520(ByteVector_1414B6460* pVector, unsigned long long nNewSize);   // 0x0000000141442520

struct Writer_1414B6460
{
    char pad00[0x48];
    ByteVector_1414B6460 tBuffer;           // 0x48
};

// Appends nSize bytes to the buffer: grows it, then copies the bytes in at the old end.
// 0x00000001414B6460
void sub_00000001414B6460(Writer_1414B6460* pWriter, const void* pData, unsigned long long nSize)
{
    ByteVector_1414B6460* pBuffer = &pWriter->tBuffer;
    unsigned long long nOldSize = pBuffer->pEnd - pBuffer->pBegin;
    sub_0000000141442520(pBuffer, nOldSize + nSize);
    if (nSize)
        memcpy(pBuffer->pBegin + nOldSize, pData, nSize);
}
