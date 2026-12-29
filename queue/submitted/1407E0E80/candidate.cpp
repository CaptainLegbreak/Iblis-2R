#include <cstring>
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
struct Control_140B431C0;
void sub_0000000140B437E0(Control_140B431C0* pControl, void* p);   // 0x0000000140B437E0
void* sub_0000000140B43680(Control_140B431C0* pControl, unsigned long long nAlign, unsigned long long nSize);   // 0x0000000140B43680
struct Registry_1405DB530;
extern Registry_1405DB530* g_0000000141C1C410;   // 0x0000000141C1C410
extern _RTL_SRWLOCK g_0000000141C1C418;   // 0x0000000141C1C418
inline void* Allocate(unsigned long long n)
{
    AcquireSRWLockExclusive(&g_0000000141C1C418);
    void* p = sub_0000000140B43680((Control_140B431C0*)g_0000000141C1C410, 1, n);
    ReleaseSRWLockExclusive(&g_0000000141C1C418);
    return p;
}
inline void Free(void* p)
{
    AcquireSRWLockExclusive(&g_0000000141C1C418);
    sub_0000000140B437E0((Control_140B431C0*)g_0000000141C1C410, p);
    ReleaseSRWLockExclusive(&g_0000000141C1C418);
}
struct Bytes_1407E0E80
{
    unsigned char* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Erase(unsigned char* pFirst, unsigned char* pLast)
    {
        if (pFirst != pLast)
        {
            const long long n = pData + nSize - pLast;
            memcpy(pFirst, pLast, n);
            nSize = pFirst + n - pData;
        }
    }
    void Reserve(unsigned long long nMinimum)
    {
        if (nMinimum > nCapacity)
        {
            unsigned long long n = nCapacity + nCapacity / 2;
            if (n < nMinimum)
                n = nMinimum;
            nCapacity = n;
            unsigned char* pNew = static_cast<unsigned char*>(Allocate(n));
            unsigned char* pOut = pNew;
            for (unsigned char *p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pOut)
                *pOut = *p;
            if (!bNotOwned)
                Free(pData);
            bNotOwned = 0;
            pData = pNew;
        }
    }
    void Resize(unsigned long long n);
};

// 0x00000001407E0E80
void Bytes_1407E0E80::Resize(unsigned long long n)
{
    if (n < nSize)
        Erase(pData + n, pData + nSize);
    else if (n > nSize)
    {
        Reserve(n);
        unsigned char* pFirst = pData + nSize;
        unsigned char* pLast = pData + n;
        memset(pFirst, 0, pLast - pFirst);
        nSize = n;
    }
}
