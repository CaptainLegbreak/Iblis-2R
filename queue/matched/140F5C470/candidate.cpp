struct Key_140F5C470 { Key_140F5C470() {} unsigned long long nId; unsigned int nFirst; unsigned int nSecond; unsigned int nKind; };
struct Source_140F5C470 { unsigned long long nId; unsigned int nFirst; unsigned int nSecond; };
void* sub_0000000140F58AF0(void* pTarget, void* pUnused, Key_140F5C470* pKey, void* pExtra);   // 0x0000000140F58AF0

// 0x0000000140F5C470
void* sub_0000000140F5C470(const Source_140F5C470* pThis, void* pTarget, void* pExtra)
{
    Key_140F5C470 tKey;
    tKey.nId = pThis->nId;
    tKey.nFirst = pThis->nFirst;
    tKey.nKind = 0x1f;
    tKey.nSecond = pThis->nSecond;
    return sub_0000000140F58AF0(pTarget, nullptr, &tKey, pExtra);
}
