extern "C" __declspec(dllimport) unsigned long __stdcall SetFilePointer(void* hFile, long lDistanceToMove, long* lpDistanceToMoveHigh, unsigned long dwMoveMethod);
struct D2File140B28AD0Strc
{
    char pUnused00[0x18];
    void* hFile;
    long long nPosition;
};

// Seeks to an absolute position unless already there; a failed seek forgets the cached position.
// 0x0000000140B28AD0
bool sub_0000000140B28AD0(D2File140B28AD0Strc* pFile, long long nPosition)
{
    if (pFile->nPosition != nPosition)
    {
        long nHigh = (long)(nPosition >> 32);
        if (SetFilePointer(pFile->hFile, (long)nPosition, &nHigh, 0) == (unsigned long)-1)
        {
            pFile->nPosition = -1;
            return false;
        }
        pFile->nPosition = nPosition;
    }
    return true;
}
