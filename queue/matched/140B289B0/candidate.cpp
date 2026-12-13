extern "C" __declspec(dllimport) unsigned long __stdcall SetFilePointer(void* hFile, long lDistanceToMove, long* lpDistanceToMoveHigh, unsigned long dwMoveMethod);
extern void* g_0000000141776BC0[];   // 0x0000000141776BC0

struct FileStream_140B289B0
{
    void** pVtbl;           // 0x00
    void* p08;              // 0x08
    int nMode;              // 0x10
    void* hFile;            // 0x18
    long long nPosition;    // 0x20
};

// Wraps an open file handle and rewinds it; the position is 0 when the seek works and -1 when it fails.
// The third argument's own slot receives the seek's high word.
// 0x0000000140B289B0
FileStream_140B289B0* sub_0000000140B289B0(FileStream_140B289B0* pThis, void* hFile, long long nHigh)
{
    pThis->nMode = 1;
    pThis->p08 = 0;
    pThis->pVtbl = g_0000000141776BC0;
    pThis->hFile = hFile;
    pThis->nPosition = -1;
    *reinterpret_cast<long*>(&nHigh) = 0;
    pThis->nPosition = SetFilePointer(hFile, 0, reinterpret_cast<long*>(&nHigh), 0) != 0xFFFFFFFF ? 0 : -1;
    return pThis;
}
