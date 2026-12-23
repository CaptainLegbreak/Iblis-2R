// A file stream buffer's setbuf: switches the file to unbuffered when no buffer is given, then re-initialises.
struct FILE;
extern "C" int setvbuf(FILE* pFile, char* pBuffer, int nMode, unsigned long long nSize);

struct _iobuf;
struct FileBuf_14139D070
{
    void _Init(_iobuf* _File, int _Which);   // 0x000000014139D070
    char unk0x00[0x80];
    FILE* pFile;                            // 0x80

    FileBuf_14139D070* SetBuf(char* pBuffer, long long nCount);
};


// 0x000000014139C0D0
FileBuf_14139D070* FileBuf_14139D070::SetBuf(char* pBuffer, long long nCount)
{
    int nMode = pBuffer == nullptr && nCount == 0 ? 4 : 0;
    if (pFile == nullptr || setvbuf(pFile, pBuffer, nMode, nCount) != 0)
        return nullptr;
    this->_Init((_iobuf*)pFile, 1);
    return this;
}
