extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct sub_0000000140DAFBD0_File
{
    char aUnk00[0x210];
    void* hFile;                            // 0x210
};

// 0x0000000140DAFBD0
int sub_0000000140DAFBD0(sub_0000000140DAFBD0_File* pFile)
{
    void* hFile = pFile->hFile;
    if (!hFile)
        return 0;
    int nResult = 0;
    if (hFile == reinterpret_cast<void*>(-1))
        nResult = 0x13;
    else
        CloseHandle(hFile);
    pFile->hFile = nullptr;
    return nResult;
}
