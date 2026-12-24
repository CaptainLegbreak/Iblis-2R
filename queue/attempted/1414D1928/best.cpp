struct _Collvec
{
    unsigned int _Page;                     // 0x00
    wchar_t* _LocaleName;                   // 0x08
};

int sub_00000001414C0314(const char* pFirst1, const char* pLast1, const char* pFirst2, const char* pLast2, const _Collvec* pColl);   // 0x00000001414C0314

struct Collate_1414D1928
{
    void* pVtbl;                            // 0x00
    unsigned long long nRefs;               // 0x08
    _Collvec coll;                          // 0x10
};

// 0x00000001414D1928
int sub_00000001414D1928(const Collate_1414D1928* pThis, const char* pFirst1, const char* pLast1, const char* pFirst2, const char* pLast2)
{
    const int nResult = sub_00000001414C0314(pFirst1, pLast1, pFirst2, pLast2, &pThis->coll);
    int nSign = nResult != 0;
    if (nResult < 0)
        nSign = -1;
    return nSign;
}
