struct _iobuf;
extern "C" int __cdecl fclose(_iobuf* pFile);

struct sub_0000000140BEA160Strc
{
    void* pUnk0;
    _iobuf* pFile;
};

// 0x0000000140BEA160
bool sub_0000000140BEA160(sub_0000000140BEA160Strc* p)
{
    if (p->pFile)
    {
        fclose(p->pFile);
        p->pFile = nullptr;
    }
    return true;
}
