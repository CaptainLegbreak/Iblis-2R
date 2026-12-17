// Flushes the file whose handle the object keeps at +0x18.

struct sub_0000000141168320_File
{
    char _unk0x00[0x18];
    void* hFile;                                     // +0x18
};

extern "C" __declspec(dllimport) int __stdcall FlushFileBuffers(void* hFile);

// 0x0000000141168320
bool sub_0000000141168320(sub_0000000141168320_File* pFile)
{
    return FlushFileBuffers(pFile->hFile) != 0;
}
