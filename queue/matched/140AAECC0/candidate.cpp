// Ported from D2R 93847 0x0000000141168320 by tools/port93847.py (pair: same code, exact). The 93847 comments below are kept.
// Flushes the file whose handle the object keeps at +0x18.

struct sub_0000000140AAECC0_File
{
    char _unk0x00[0x18];
    void* hFile;                                     // +0x18
};

extern "C" __declspec(dllimport) int __stdcall FlushFileBuffers(void* hFile);

// 0x0000000140AAECC0
bool sub_0000000140AAECC0(sub_0000000140AAECC0_File* pFile)
{
    return FlushFileBuffers(pFile->hFile) != 0;
}
