struct _Collvec
{
    unsigned int _Page;                     // 0x00
    wchar_t* _LocaleName;                   // 0x08
};

extern "C" int __cdecl _Wcscoll(const wchar_t* pFirst1, const wchar_t* pLast1, const wchar_t* pFirst2, const wchar_t* pLast2, const _Collvec* pColl);

struct Collate_1414D196C
{
    void* pVtbl;                            // 0x00
    unsigned long long nRefs;               // 0x08
    _Collvec coll;                          // 0x10
};

// 0x00000001414D196C
int sub_00000001414D196C(const Collate_1414D196C* pThis, const wchar_t* pFirst1, const wchar_t* pLast1, const wchar_t* pFirst2, const wchar_t* pLast2)
{
    const int nResult = _Wcscoll(pFirst1, pLast1, pFirst2, pLast2, &pThis->coll);
    int nSign = nResult != 0;
    if (nResult < 0)
        nSign = -1;
    return nSign;
}
