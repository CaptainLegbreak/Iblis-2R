struct _iobuf;
extern "C" int __cdecl fclose(_iobuf* pFile);

struct sub_0000000140B6F570Strc
{
    void* pUnk0;
    _iobuf* pFile;
};

// 0x0000000140B6F570
bool sub_0000000140B6F570(sub_0000000140B6F570Strc* p)
{
    if (p->pFile)
    {
        fclose(p->pFile);
        p->pFile = nullptr;
    }
    return true;
}
