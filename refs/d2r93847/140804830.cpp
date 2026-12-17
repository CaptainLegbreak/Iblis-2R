// Flushes the file whose handle the object keeps at +0x38.

struct sub_0000000140B481D0_File
{
    char _unk0x00[0x38];
    void* hFile;                                     // +0x38
};

extern "C" __declspec(dllimport) int __stdcall FlushFileBuffers(void* hFile);

// 0x0000000140B481D0
bool sub_0000000140B481D0(sub_0000000140B481D0_File* pFile)
{
    return FlushFileBuffers(pFile->hFile) != 0;
}
