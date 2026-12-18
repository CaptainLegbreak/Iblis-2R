// Closes the file: clears the flag at +0x88, closes the FILE* at +0x00 (fclose) and clears it; returns 0.

struct _iobuf;
extern "C" int __cdecl fclose(_iobuf* pStream);

struct sub_00000001415F7330_File
{
    _iobuf* pStream;                                 // +0x00
    char _unk0x08[0x80];
    bool b88;                                        // +0x88
};

// 0x00000001415F7330
int sub_00000001415F7330(sub_00000001415F7330_File* pFile)
{
    if (pFile->b88)
    {
        pFile->b88 = false;
    }
    if (pFile->pStream)
    {
        fclose(pFile->pStream);
        pFile->pStream = nullptr;
    }

    return 0;
}
