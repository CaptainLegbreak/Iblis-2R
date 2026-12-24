struct _FILETIME_140BA0FC0
{
    unsigned long dwLowDateTime;
    unsigned long dwHighDateTime;
};
union _ULARGE_INTEGER_140BA0FC0
{
    struct
    {
        unsigned long LowPart;
        unsigned long HighPart;
    };
    struct
    {
        unsigned long LowPart;
        unsigned long HighPart;
    } u;
    unsigned long long QuadPart;
};
extern "C" __declspec(dllimport) void GetSystemTimeAsFileTime(_FILETIME_140BA0FC0* pTime);

struct Owner_140BA2AE0;
bool sub_0000000140BA2AE0(Owner_140BA2AE0* pThis, unsigned long long* pValue);   // 0x0000000140BA2AE0
bool sub_0000000140BA2BA0(Owner_140BA2AE0* pThis, unsigned long long* pEnd);   // 0x0000000140BA2BA0
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
bool sub_0000000140BA7B60(void* pThis, int nArg);   // 0x0000000140BA7B60
// iblis: differs callers pass a second argument (1) that the verified body never reads

// True when the seconds counted from the owner's stored time lie inside its [minimum, maximum) window.
// 0x0000000140BA0FC0
bool sub_0000000140BA0FC0(Owner_140BA2AE0* pOwner)
{
    unsigned long long nMinimum = 0;
    unsigned long long nMaximum = 0;
    if (!sub_0000000140BA2AE0(pOwner, &nMinimum))
        return false;
    sub_0000000140BA2BA0(pOwner, &nMaximum);

    long long nSeconds = 0;
    if (sub_0000000140BA7B60(reinterpret_cast<char*>(sub_0000000140B8B7B0()) + 0x545490, 1))
    {
        long long nStart = *reinterpret_cast<long long*>(reinterpret_cast<char*>(pOwner) + 0x2F040);
        if (nStart != (long long)0x8000000000000000ull)
        {
            _FILETIME_140BA0FC0 tTime;
            GetSystemTimeAsFileTime(&tTime);
            _ULARGE_INTEGER_140BA0FC0 tNow;
            tNow.HighPart = tTime.dwHighDateTime;
            tNow.LowPart = tTime.dwLowDateTime;
            nSeconds = ((long long)(tNow.QuadPart - 0x19DB1DED53E8000ull) * 100 + *reinterpret_cast<long long*>(reinterpret_cast<char*>(pOwner) + 0x2F040)) / 1000000000;
            if (nSeconds < 0)
                return false;
        }
    }
    if ((unsigned long long)nSeconds < nMinimum)
        return false;
    if (nMaximum && nMaximum <= (unsigned long long)nSeconds)
        return false;
    return true;
}
