struct Key_140FE0980 { Key_140FE0980() {} unsigned long long nId; unsigned int nFirst; unsigned int nSecond; unsigned int nKind; };
struct Source_140FE0980 { unsigned long long nId; unsigned int nFirst; unsigned int nSecond; };
void* sub_0000000140FDEA10(void* pTarget, void* pUnused, Key_140FE0980* pKey, void* pExtra, void* pMore);   // 0x0000000140FDEA10

// 0x0000000140FE0980
void* sub_0000000140FE0980(const Source_140FE0980* pThis, void* pTarget, void* pExtra, void* pMore)
{
    Key_140FE0980 tKey;
    tKey.nId = pThis->nId;
    tKey.nFirst = pThis->nFirst;
    tKey.nKind = 0x1f;
    tKey.nSecond = pThis->nSecond;
    return sub_0000000140FDEA10(pTarget, nullptr, &tKey, pExtra, pMore);
}
