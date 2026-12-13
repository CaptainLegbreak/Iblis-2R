struct _iobuf;
extern "C" int __cdecl fclose(_iobuf* pFile);

struct FileBuffer_141143220
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual int Overflow();                 // slot 4 (+0x20)

    void* pBufferBegin;                     // 0x08
    void* pBufferNext;                      // 0x10
    void* pBufferEnd;                       // 0x18
    unsigned char pad20[0x38 - 0x20];
    _iobuf* pFile;                          // 0x38
    bool bOwnsFile;                         // 0x40

    FileBuffer_141143220* Close();
};

// Flushes and closes the file buffer; returns this, or null when the flush or the close failed.
// 0x0000000141143220
FileBuffer_141143220* FileBuffer_141143220::Close()
{
    if (!pFile)
        return nullptr;
    if (pBufferBegin)
    {
        pBufferBegin = nullptr;
        pBufferNext = nullptr;
        pBufferEnd = nullptr;
    }
    FileBuffer_141143220* pResult = this;
    if (Overflow() == -1)
        pResult = nullptr;
    if (bOwnsFile && fclose(pFile) != 0)
        pResult = nullptr;
    pFile = nullptr;
    bOwnsFile = false;
    return pResult;
}
