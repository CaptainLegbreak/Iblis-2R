struct Key_140F5C330 { Key_140F5C330() {} unsigned long long nId; unsigned int nFirst; unsigned int nSecond; unsigned int nKind; };
struct Source_140F5C330 { unsigned long long nId; unsigned int nFirst; unsigned int nSecond; };
void* sub_0000000140F584B0(void* pTarget, void* pUnused, Key_140F5C330* pKey, void* pExtra);   // 0x0000000140F584B0

// 0x0000000140F5C330
void* sub_0000000140F5C330(const Source_140F5C330* pThis, void* pTarget, void* pExtra)
{
    Key_140F5C330 tKey;
    tKey.nId = pThis->nId;
    tKey.nFirst = pThis->nFirst;
    tKey.nKind = 0x22;
    tKey.nSecond = pThis->nSecond;
    return sub_0000000140F584B0(pTarget, nullptr, &tKey, pExtra);
}
