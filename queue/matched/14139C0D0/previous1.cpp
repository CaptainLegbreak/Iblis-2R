// A file stream buffer's setbuf: switches the file to unbuffered when no buffer is given, then re-initialises.
struct FILE;
extern "C" int setvbuf(FILE* pFile, char* pBuffer, int nMode, unsigned long long nSize);

struct FileBuf_14139C0D0
{
    char unk0x00[0x80];
    FILE* pFile;                            // 0x80

    FileBuf_14139C0D0* SetBuf(char* pBuffer, long long nCount);
};

void sub_000000014139D070(FileBuf_14139C0D0* pThis, FILE* pFile, int nMode);   // 0x000000014139D070

// 0x000000014139C0D0
FileBuf_14139C0D0* FileBuf_14139C0D0::SetBuf(char* pBuffer, long long nCount)
{
    int nMode = pBuffer == nullptr && nCount == 0 ? 4 : 0;
    if (pFile == nullptr || setvbuf(pFile, pBuffer, nMode, nCount) != 0)
        return nullptr;
    sub_000000014139D070(this, pFile, 1);
    return this;
}
