#include <new>

union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

struct String_1400357E0;
struct Param2_1400648B0 { unsigned long long value; };
String_1400357E0* sub_00000001400648B0(String_1400357E0* pString, const char* pText, Param2_1400648B0 nCount);   // 0x00000001400648B0

inline long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

struct String_140BA2E60
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x18];                     // 0x18

    String_140BA2E60& operator=(const String_140BA2E60& tOther)
    {
        if (this != &tOther)
            sub_00000001400648B0(reinterpret_cast<String_1400357E0*>(this), tOther.pData, { tOther.nSize });
        return *this;
    }
};
struct Result_140BA2E60
{
    unsigned long long nValue;              // 0x00
    String_140BA2E60 tFirst;                // 0x08
    String_140BA2E60 tSecond;               // 0x38

    Result_140BA2E60& operator=(const Result_140BA2E60& tOther)
    {
        nValue = tOther.nValue;
        tFirst = tOther.tFirst;
        tSecond = tOther.tSecond;
        return *this;
    }
};
struct Request_140BA2E60
{
    void* pKey;                             // 0x00
    char unk0x08[0x70 - 0x08];
    Result_140BA2E60 tResult;               // 0x70
    long long nTime;                        // 0xD8
    int nState;                             // 0xE0
    int unk0xE4;
};

template <class T, class K> inline T* Find(T* pFirst, T* const& pLast, const K& tKey)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (*pFirst == tKey)
            return pFirst;
    }
    return pLast;
}

struct Array_14081B530
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void** begin() { return pData; }
    void** end() { return pData + nCount; }
    void PushBack(void* const& pValue);
};
void sub_000000014081A580(Array_14081B530* pArray, unsigned long long nCapacity);   // 0x000000014081A580

__forceinline void Array_14081B530::PushBack(void* const& pValue)
{
    const unsigned long long nIndex = &pValue - pData;
    auto v2_r = nCount; auto& v2_ = v2_r;
    if (v2_ == nCapacity)
        sub_000000014081A580(this, nCapacity + 1);
    if (nIndex < v2_)
        new (pData + v2_) void*(pData[nIndex]);
    else
        new (pData + v2_) void*(pValue);
    ++nCount;
}


struct Requests_140BA2E60
{
    char unk0x0000[0x28];
    Request_140BA2E60* pRequests;           // 0x0028
    unsigned long long nRequests;           // 0x0030
    char unk0x0038[0xB580 - 0x38];
    Array_14081B530 tQueue;                 // 0xB580

    Request_140BA2E60* FindRequest(void* const& pKey)
    {
        for (Request_140BA2E60* p = pRequests, *pEnd = pRequests + nRequests; p != pEnd; ++p)
        {
            if (p->pKey == pKey)
                return p;
        }
        return nullptr;
    }
    int sub_0000000140BA2E60(void* pKey, bool bRetry, Result_140BA2E60* pResult);
};

// The state of the request with the key: a finished one hands out its result, an idle one is queued again when its
// time has passed.
// 0x0000000140BA2E60
int Requests_140BA2E60::sub_0000000140BA2E60(void* pKey, bool bRetry, Result_140BA2E60* pResult)
{
    int nResult = 0;
    Request_140BA2E60* p = FindRequest(pKey);
    if (p)
    {
        if (p->nState == 3)
            *pResult = p->tResult;
        else if (p->nState == 0 && bRetry)
        {
            const long long nNow = TIME_GetNanoseconds();
            if (p->nTime < nNow)
            {
                p->nState = 2;
                p->nTime = nNow + 600000000000ll;
                Array_14081B530& tKeys = tQueue;
                if ((unsigned long long)(Find(tKeys.begin(), tKeys.end(), pKey) - tKeys.pData) == tKeys.nCount)
                    tKeys.PushBack(pKey);
            }
        }
        nResult = p->nState;
    }
    return nResult;
}
