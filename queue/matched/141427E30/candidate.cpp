extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);

struct ByteVector_141427E30
{
    char* pBegin;
    char* pEnd;
    char* pCapacity;
};

void sub_00000001413B3EE0(ByteVector_141427E30* pVector, unsigned long long nNewSize);   // 0x00000001413B3EE0

struct Writer_141427E30
{
    char pad00[0x48];
    ByteVector_141427E30 tBuffer;           // 0x48
};

// Appends nSize bytes to the buffer: grows it, then copies the bytes in at the old end.
// 0x0000000141427E30
void sub_0000000141427E30(Writer_141427E30* pWriter, const void* pData, unsigned long long nSize)
{
    ByteVector_141427E30* pBuffer = &pWriter->tBuffer;
    unsigned long long nOldSize = pBuffer->pEnd - pBuffer->pBegin;
    sub_00000001413B3EE0(pBuffer, nOldSize + nSize);
    if (nSize)
        memcpy(pBuffer->pBegin + nOldSize, pData, nSize);
}
