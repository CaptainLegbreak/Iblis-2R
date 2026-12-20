// Reads up to 4 GB - 1 bytes at an absolute position, trying up to three times (10 ms apart); the bytes read go to
// *pRead when given and advance the cached position. A failed read forgets the cached position.
extern "C" __declspec(dllimport) unsigned long __stdcall SetFilePointer(void* hFile, long lDistanceToMove, long* lpDistanceToMoveHigh, unsigned long dwMoveMethod);
extern "C" __declspec(dllimport) int __stdcall ReadFile(void* hFile, void* lpBuffer, unsigned long nNumberOfBytesToRead,
    unsigned long* lpNumberOfBytesRead, void* lpOverlapped);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct D2File140B28AD0Strc
{
    char pUnused00[0x18];
    void* hFile;
    long long nPosition;
};

bool sub_0000000140B28AD0(D2File140B28AD0Strc* pFile, long long nPosition);   // 0x0000000140B28AD0

// 0x0000000140B28B30
bool sub_0000000140B28B30(D2File140B28AD0Strc* pFile, void* pBuffer, long long nPosition, unsigned long long nSize,
    unsigned long long* pRead)
{
    if (!sub_0000000140B28AD0(pFile, nPosition))
        return false;
    unsigned long dwRead;
    unsigned long long* pOut = pRead ? pRead : (unsigned long long*)&dwRead;
    for (int i = 0; i < 3; i++)
    {
        unsigned long nToRead = nSize < 0xFFFFFFFF ? (unsigned long)nSize : 0xFFFFFFFF;
        if (ReadFile(pFile->hFile, pBuffer, nToRead, &dwRead, nullptr))
        {
            unsigned long long nRead = dwRead;
            *pOut = nRead;
            pFile->nPosition += nRead;
            return true;
        }
        pFile->nPosition = -1;
        Sleep(10);
    }
    return false;
}
