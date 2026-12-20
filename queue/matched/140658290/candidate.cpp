#include <strsafe.h>

// strsafe.h's StringCchCatW, compiled out of line.
// 0x0000000140658290
HRESULT sub_0000000140658290(STRSAFE_LPWSTR pszDest, size_t cchDest, STRSAFE_LPCWSTR pszSrc)
{
    return StringCchCatW(pszDest, cchDest, pszSrc);
}
