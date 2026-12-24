struct Key_140F5C570 { Key_140F5C570() {} unsigned long long nId; unsigned int nFirst; unsigned int nSecond; unsigned int nKind; };
struct Source_140F5C570 { unsigned long long nId; unsigned int nFirst; unsigned int nSecond; };
void* sub_0000000140F5A740(void* pTarget, void* pUnused, Key_140F5C570* pKey, void* pExtra, void* pMore);   // 0x0000000140F5A740

// 0x0000000140F5C570
void* sub_0000000140F5C570(const Source_140F5C570* pThis, void* pTarget, void* pExtra, void* pMore, void* pOther)
{
    Key_140F5C570 tKey;
    tKey.nId = pThis->nId;
    tKey.nFirst = pThis->nFirst;
    tKey.nKind = 0x1f;
    tKey.nSecond = pThis->nSecond;
    return sub_0000000140F5A740(pTarget, pOther, &tKey, pExtra, pMore);
}
