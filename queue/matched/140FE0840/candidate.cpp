struct Key_140FE0840 { Key_140FE0840() {} unsigned long long nId; unsigned int nFirst; unsigned int nSecond; unsigned int nKind; };
struct Source_140FE0840 { unsigned long long nId; unsigned int nFirst; unsigned int nSecond; };
void* sub_0000000140FDEA10(void* pTarget, void* pUnused, Key_140FE0840* pKey, void* pExtra, void* pMore);   // 0x0000000140FDEA10

// 0x0000000140FE0840
void* sub_0000000140FE0840(const Source_140FE0840* pThis, void* pTarget, void* pExtra, void* pMore, void* pOther)
{
    Key_140FE0840 tKey;
    tKey.nId = pThis->nId;
    tKey.nFirst = pThis->nFirst;
    tKey.nKind = 0x1f;
    tKey.nSecond = pThis->nSecond;
    return sub_0000000140FDEA10(pTarget, pOther, &tKey, pExtra, pMore);
}
