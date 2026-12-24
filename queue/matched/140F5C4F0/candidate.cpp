struct Key_140F5C4F0 { Key_140F5C4F0() {} unsigned long long nId; unsigned int nFirst; unsigned int nSecond; unsigned int nKind; };
struct Source_140F5C4F0 { unsigned long long nId; unsigned int nFirst; unsigned int nSecond; };
void* sub_0000000140F58AF0(void* pTarget, void* pUnused, Key_140F5C4F0* pKey, void* pExtra);   // 0x0000000140F58AF0

// 0x0000000140F5C4F0
void* sub_0000000140F5C4F0(const Source_140F5C4F0* pThis, void* pTarget, void* pExtra)
{
    Key_140F5C4F0 tKey;
    tKey.nId = pThis->nId;
    tKey.nFirst = pThis->nFirst;
    tKey.nKind = 0x21;
    tKey.nSecond = pThis->nSecond;
    return sub_0000000140F58AF0(pTarget, nullptr, &tKey, pExtra);
}
