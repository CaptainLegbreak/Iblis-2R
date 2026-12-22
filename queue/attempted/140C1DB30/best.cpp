#include <new>

union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

struct String_140035890;
struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount);   // 0x0000000140069E00

inline long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

struct String_140C1DB30
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x18];                     // 0x18

    String_140C1DB30& operator=(const String_140C1DB30& tOther)
    {
        if (this != &tOther)
            sub_0000000140069E00(reinterpret_cast<String_140035890*>(this), tOther.pData, { tOther.nSize });
        return *this;
    }
};
struct Result_140C1DB30
{
    unsigned long long nValue;              // 0x00
    String_140C1DB30 tFirst;                // 0x08
    String_140C1DB30 tSecond;               // 0x38

    Result_140C1DB30& operator=(const Result_140C1DB30& tOther)
    {
        nValue = tOther.nValue;
        tFirst = tOther.tFirst;
        tSecond = tOther.tSecond;
        return *this;
    }
};
struct Request_140C1DB30
{
    void* pKey;                             // 0x00
    char unk0x08[0x70 - 0x08];
    Result_140C1DB30 tResult;               // 0x70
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

struct Array_14088C930
{
    void** pData;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void** begin() { return pData; }
    void** end() { return pData + nCount; }
    void PushBack(void* const& pValue);
};
void sub_000000014088B980(Array_14088C930* pArray, unsigned long long nCapacity);   // 0x000000014088B980

__forceinline void Array_14088C930::PushBack(void* const& pValue)
{
    const unsigned long long nIndex = &pValue - pData;
    auto v2_r = nCount; auto& v2_ = v2_r;
    if (v2_ == nCapacity)
        sub_000000014088B980(this, nCapacity + 1);
    if (nIndex < v2_)
        new (pData + v2_) void*(pData[nIndex]);
    else
        new (pData + v2_) void*(pValue);
    ++nCount;
}


struct Requests_140C1DB30
{
    char unk0x0000[0x28];
    Request_140C1DB30* pRequests;           // 0x0028
    unsigned long long nRequests;           // 0x0030
    char unk0x0038[0xB580 - 0x38];
    Array_14088C930 tQueue;                 // 0xB580

    Request_140C1DB30* FindRequest(void* const& pKey)
    {
        for (Request_140C1DB30* p = pRequests, *pEnd = pRequests + nRequests; p != pEnd; ++p)
        {
            if (p->pKey == pKey)
                return p;
        }
        return nullptr;
    }
    int sub_0000000140C1DB30(void* pKey, bool bRetry, Result_140C1DB30* pResult);
};

// The state of the request with the key: a finished one hands out its result, an idle one is queued again when its
// time has passed.
// 0x0000000140C1DB30
int Requests_140C1DB30::sub_0000000140C1DB30(void* pKey, bool bRetry, Result_140C1DB30* pResult)
{
    int nResult = 0;
    Request_140C1DB30* p = FindRequest(pKey);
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
                Array_14088C930& tKeys = tQueue;
                if ((unsigned long long)(Find(tKeys.begin(), tKeys.end(), pKey) - tKeys.pData) == tKeys.nCount)
                    tKeys.PushBack(pKey);
            }
        }
        nResult = p->nState;
    }
    return nResult;
}
