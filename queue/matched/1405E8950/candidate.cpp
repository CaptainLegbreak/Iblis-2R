#include <strsafe.h>

// strsafe.h's StringCchCatW, compiled out of line.
// 0x00000001405E8950
HRESULT sub_00000001405E8950(STRSAFE_LPWSTR pszDest, size_t cchDest, STRSAFE_LPCWSTR pszSrc)
{
    return StringCchCatW(pszDest, cchDest, pszSrc);
}
