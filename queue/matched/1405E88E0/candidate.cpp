// 0x00000001405E88E0  lane 2r-djd1
// StringCchCopyW from the Windows SDK's strsafe.h, compiled into the game (inline strsafe functions).
typedef long HRESULT;
typedef unsigned long long size_t_1405E88E0;

#define STRSAFE_MAX_CCH 2147483647
#define STRSAFE_MAX_LENGTH (STRSAFE_MAX_CCH - 1)
#define S_OK ((HRESULT)0)
#define STRSAFE_E_INSUFFICIENT_BUFFER ((HRESULT)0x8007007AL)
#define STRSAFE_E_INVALID_PARAMETER ((HRESULT)0x80070057L)

static __forceinline HRESULT StringValidateDestW(const wchar_t* pszDest, size_t_1405E88E0 cchDest, size_t_1405E88E0 cchMax)
{
    HRESULT hr = S_OK;
    if ((cchDest == 0) || (cchDest > cchMax))
        hr = STRSAFE_E_INVALID_PARAMETER;
    return hr;
}

static __forceinline HRESULT StringCopyWorkerW(wchar_t* pszDest, size_t_1405E88E0 cchDest, size_t_1405E88E0* pcchNewDestLength, const wchar_t* pszSrc, size_t_1405E88E0 cchToCopy)
{
    HRESULT hr = S_OK;
    size_t_1405E88E0 cchNewDestLength = 0;

    while (cchDest && cchToCopy && (*pszSrc != L'\0'))
    {
        *pszDest++ = *pszSrc++;
        cchDest--;
        cchToCopy--;
        cchNewDestLength++;
    }

    if (cchDest == 0)
    {
        pszDest--;
        cchNewDestLength--;
        hr = STRSAFE_E_INSUFFICIENT_BUFFER;
    }

    *pszDest = L'\0';

    if (pcchNewDestLength)
        *pcchNewDestLength = cchNewDestLength;

    return hr;
}

// 0x00000001405E88E0
HRESULT sub_00000001405E88E0(wchar_t* pszDest, size_t_1405E88E0 cchDest, const wchar_t* pszSrc)
{
    HRESULT hr = StringValidateDestW(pszDest, cchDest, STRSAFE_MAX_CCH);

    if (hr >= 0)
    {
        hr = StringCopyWorkerW(pszDest, cchDest, 0, pszSrc, STRSAFE_MAX_LENGTH);
    }
    else if (cchDest > 0)
    {
        *pszDest = L'\0';
    }

    return hr;
}
