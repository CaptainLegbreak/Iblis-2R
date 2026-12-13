extern "C" __declspec(dllimport) int __stdcall GetFileSizeEx(void* hFile, long long* pnSize);

struct File_0000000140B28CE0 { char pad0[0x18]; void* hFile; };

// 0x0000000140B28CE0
bool sub_0000000140B28CE0(File_0000000140B28CE0* pFile, long long* pnSize)
{
    long long nSize;
    if (!GetFileSizeEx(pFile->hFile, &nSize))
    {
        *pnSize = 0;
        return false;
    }
    *pnSize = nSize;
    return true;
}
