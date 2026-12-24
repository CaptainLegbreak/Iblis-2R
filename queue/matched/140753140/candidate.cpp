extern "C" int _Strcoll(const char* pFirst1, const char* pLast1, const char* pFirst2, const char* pLast2, const void* pCollvec);

struct Collate_140753140
{
    char pad0[0x10];
    char tCollvec[0x8];     // 0x10
};

// 0x0000000140753140
int sub_0000000140753140(Collate_140753140* pCollate, const char* pFirst1, const char* pLast1, const char* pFirst2, const char* pLast2)
{
    int nResult = _Strcoll(pFirst1, pLast1, pFirst2, pLast2, pCollate->tCollvec);
    if (nResult < 0)
        return -1;
    return nResult != 0;
}
