typedef void* HANDLE;
typedef unsigned long DWORD;
typedef long LONG;
extern "C" __declspec(dllimport) DWORD __stdcall SetFilePointer(HANDLE hFile, LONG lDistanceToMove, LONG* lpDistanceToMoveHigh, DWORD dwMoveMethod);

struct File_140DAFD30 { char pad[0x210]; HANDLE hFile; };

// 0x0000000140DAFD30
int sub_0000000140DAFD30(File_140DAFD30* pFile, LONG nOffset)
{
    return SetFilePointer(pFile->hFile, nOffset, nullptr, 0) == 0xFFFFFFFF ? 0x13 : 0;
}
