// Reads a part of an archive file, first through the cache and then without it, and reports both errors when neither works.
extern "C" void* __cdecl memcpy(void*, const void*, unsigned long long);
#pragma intrinsic(memcpy)

struct Archive_140AA2F20
{
    char pad00[0x24];
    char szName[1];                         // 0x24
};
struct File_140AA2F20
{
    char pad00[0x1C];
    char szName[0x114];                     // 0x1C
    Archive_140AA2F20* pArchive;            // 0x130
};

int sub_0000000140AA2630(File_140AA2F20* pFile, int nLocation, void* pBuffer, int nBytes, unsigned int* pBytesRead, int nMode);   // 0x0000000140AA2630
unsigned long long sub_00000001401F33B0(char* pBuffer, const char* pText, unsigned long long nSize);   // 0x00000001401F33B0
const char* sub_0000000140AA2550(int nError);   // 0x0000000140AA2550
int sub_0000000140B58AC0(int nKind, void* pFirst, void* pUnused, void* pSecond, bool bRecoverable, int nExitCode, int nSkip);   // 0x0000000140B58AC0
// iblis: differs the callers pass seven arguments; the body reads three of them

template <unsigned long long N>
__forceinline void CopyText(char* szTo, const char (&szFrom)[N])
{
    memcpy(szTo, szFrom, N - 1);
    szTo[N - 1] = 0;
}

// 0x0000000140AA2F20
unsigned int sub_0000000140AA2F20(File_140AA2F20* pFile, int nLocation, void* pBuffer, int nBytes)
{
    unsigned int nBytesRead;
    const int nCachedError = sub_0000000140AA2630(pFile, nLocation, pBuffer, nBytes, &nBytesRead, 0);
    if (nCachedError == 0)
        return nBytesRead;
    const int nRawError = sub_0000000140AA2630(pFile, nLocation, pBuffer, nBytes, &nBytesRead, 1);
    if (nRawError == 0)
        return nBytesRead;

    char szDescription[256];
    CopyText(szDescription, "File        = ");
    sub_00000001401F33B0(szDescription, pFile->szName, sizeof(szDescription));
    sub_00000001401F33B0(szDescription, "\nCached Read = ", sizeof(szDescription));
    sub_00000001401F33B0(szDescription, sub_0000000140AA2550(nCachedError), sizeof(szDescription));
    sub_00000001401F33B0(szDescription, "\nRaw Read    = ", sizeof(szDescription));
    sub_00000001401F33B0(szDescription, sub_0000000140AA2550(nRawError), sizeof(szDescription));
    sub_0000000140B58AC0(0x85100083, pFile->pArchive->szName, (void*)-4, szDescription, false, 1, 0);
    return 0;
}
