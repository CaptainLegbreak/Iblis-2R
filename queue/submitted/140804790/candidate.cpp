union D2LargeInteger140804790
{
    long long QuadPart;
};

extern "C" __declspec(dllimport) int __stdcall SetFilePointerEx(void* hFile, D2LargeInteger140804790 liDistanceToMove, D2LargeInteger140804790* lpNewFilePointer, unsigned long dwMoveMethod);

struct D2File140804790Strc
{
    char pad0x00[0x28];
    void* hFile;                        // 0x28
};

extern const unsigned long g_0000000141756BE8[];   // 0x0000000141756BE8

// Seeks the file; nOrigin indexes the table of Windows move methods.
// 0x0000000140804790
bool sub_0000000140804790(D2File140804790Strc* pFile, D2LargeInteger140804790 liOffset, int nOrigin)
{
    return SetFilePointerEx(pFile->hFile, liOffset, nullptr, g_0000000141756BE8[nOrigin]) != 0;
}
