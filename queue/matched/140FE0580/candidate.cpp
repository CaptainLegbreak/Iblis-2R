struct Key_140FE0580 { Key_140FE0580() {} unsigned long long nId; unsigned int nFirst; unsigned int nSecond; unsigned int nKind; };
struct Source_140FE0580 { unsigned long long nId; unsigned int nFirst; unsigned int nSecond; };
void* sub_0000000140FDC780(void* pTarget, void* pUnused, Key_140FE0580* pKey, void* pExtra);   // 0x0000000140FDC780

// 0x0000000140FE0580
void* sub_0000000140FE0580(const Source_140FE0580* pThis, void* pTarget, void* pExtra)
{
    Key_140FE0580 tKey;
    tKey.nId = pThis->nId;
    tKey.nFirst = pThis->nFirst;
    tKey.nKind = 0x20;
    tKey.nSecond = pThis->nSecond;
    return sub_0000000140FDC780(pTarget, nullptr, &tKey, pExtra);
}
