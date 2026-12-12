struct Key_140FE0740 { Key_140FE0740() {} unsigned long long nId; unsigned int nFirst; unsigned int nSecond; unsigned int nKind; };
struct Source_140FE0740 { unsigned long long nId; unsigned int nFirst; unsigned int nSecond; };
void* sub_0000000140FDCDC0(void* pTarget, void* pUnused, Key_140FE0740* pKey, void* pExtra);   // 0x0000000140FDCDC0

// 0x0000000140FE0740
void* sub_0000000140FE0740(const Source_140FE0740* pThis, void* pTarget, void* pExtra)
{
    Key_140FE0740 tKey;
    tKey.nId = pThis->nId;
    tKey.nFirst = pThis->nFirst;
    tKey.nKind = 0x1f;
    tKey.nSecond = pThis->nSecond;
    return sub_0000000140FDCDC0(pTarget, nullptr, &tKey, pExtra);
}
