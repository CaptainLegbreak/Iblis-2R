extern "C" __declspec(dllimport) int __stdcall SetEndOfFile(void* hFile);

struct D2File140B28D20Strc
{
    void* pVTable;                      // 0x00
    char pad0x08[0x18 - 0x08];
    void* hFile;                        // 0x18
};

struct D2File140B28AD0Strc;
bool sub_0000000140B28AD0(D2File140B28AD0Strc* pFile, long long nPosition);   // 0x0000000140B28AD0

// Truncates the file at nPosition.
// 0x0000000140B28D20
bool sub_0000000140B28D20(D2File140B28D20Strc* pFile, long long nPosition)
{
    if (!sub_0000000140B28AD0((D2File140B28AD0Strc*)pFile, nPosition))
    {
        return false;
    }
    return SetEndOfFile(pFile->hFile) != 0;
}
