struct _iobuf;
extern "C" int __cdecl fflush(_iobuf* pFile);

struct FileBuffer_14139C080
{
    virtual ~FileBuffer_14139C080();
    virtual void Slot1();
    virtual void Slot2();
    virtual int Overflow(int nChar);

    char pad8[0x80 - 8];
    _iobuf* pFile;   // 0x80

    int Sync();
};

// 0x000000014139C080
int FileBuffer_14139C080::Sync()
{
    return pFile == nullptr || Overflow(-1) == -1 || 0 <= fflush(pFile) ? 0 : -1;
}
