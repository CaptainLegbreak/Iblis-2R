struct Key_140FE0600 { Key_140FE0600() {} unsigned long long nId; unsigned int nFirst; unsigned int nSecond; unsigned int nKind; };
struct Source_140FE0600 { unsigned long long nId; unsigned int nFirst; unsigned int nSecond; };
void* sub_0000000140FDC780(void* pTarget, void* pUnused, Key_140FE0600* pKey, void* pExtra);   // 0x0000000140FDC780

// 0x0000000140FE0600
void* sub_0000000140FE0600(const Source_140FE0600* pThis, void* pTarget, void* pExtra)
{
    Key_140FE0600 tKey;
    tKey.nId = pThis->nId;
    tKey.nFirst = pThis->nFirst;
    tKey.nKind = 0x22;
    tKey.nSecond = pThis->nSecond;
    return sub_0000000140FDC780(pTarget, nullptr, &tKey, pExtra);
}
