extern "C" __declspec(dllimport) int __stdcall WriteFile(void* hFile, const void* lpBuffer, unsigned long nNumberOfBytesToWrite, unsigned long* lpNumberOfBytesWritten, void* lpOverlapped);
struct D2File140B28AD0Strc
{
    char pUnused00[0x18];
    void* hFile;
    long long nPosition;
};
bool sub_0000000140B28AD0(D2File140B28AD0Strc* pFile, long long nPosition);   // 0x0000000140B28AD0

// Writes a buffer at an absolute position, in chunks of at most 4 GB - 1; a failed or short write forgets the
// cached position.
// 0x0000000140B28C00
bool sub_0000000140B28C00(D2File140B28AD0Strc* pFile, const void* pData, long long nPosition, unsigned long long nSize)
{
    if (!sub_0000000140B28AD0(pFile, nPosition))
        return false;
    while (nSize)
    {
        unsigned long nChunk = nSize < 0xFFFFFFFF ? (unsigned long)nSize : 0xFFFFFFFF;
        unsigned long nWritten;
        if (!WriteFile(pFile->hFile, pData, nChunk, &nWritten, nullptr) || nWritten != nChunk)
        {
            pFile->nPosition = -1;
            return false;
        }
        pFile->nPosition = nPosition + nWritten;
        nSize -= nWritten;
    }
    return true;
}
