struct Error_1409D5910
{
    char nCode;                         // 0x00
    char nCategory;                     // 0x01
    long hResult;                       // 0x04

    Error_1409D5910() {}
    explicit Error_1409D5910(int n) : nCode((char)n), nCategory(0), hResult(0) {}
};

inline void SetError_1409D5910(Error_1409D5910* pError, long hResult)
{
    switch (hResult)
    {
    case 0:
        pError->nCode = 0;
        pError->nCategory = 4;
        pError->hResult = 0;
        break;
    case (long)0x8007000E:
        pError->nCode = 2;
        pError->nCategory = 4;
        pError->hResult = hResult;
        break;
    case (long)0x887A0001:
    case (long)0x887A0005:
    case (long)0x887A0006:
    case (long)0x887A0007:
    case (long)0x887A0020:
        pError->nCode = 3;
        pError->nCategory = 4;
        pError->hResult = hResult;
        break;
    default:
        pError->nCode = 1;
        pError->nCategory = 4;
        pError->hResult = hResult;
        break;
    }
}
inline Error_1409D5910 MakeError_1409D5910(long hResult)
{
    Error_1409D5910 tError;
    SetError_1409D5910(&tError, hResult);
    return tError;
}

struct ID3D11Device_1409D4430
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual long GetDeviceRemovedReason();   // 0x138
};
struct ID3D11Asynchronous_1409D4430
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual unsigned int GetDataSize();   // 0x38
};

// A time value kept in a one-member struct, as a duration or time-point type would be.
template <class T> struct OneMember { T v; };

template <class T> struct Vector_1409D4430
{
    T* pItems;                              // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    T& operator[](unsigned long long i) { return pItems[i]; }
    unsigned long long size() const { return nCount; }
    T* begin() { return pItems; }
    T* end() { return pItems + nCount; }
    void clear();
};

struct Buffer_1409D4430
{
    char aUnknown00[0x18];
    void* pMemory;                          // 0x18
};
struct D3D11_QUERY_DATA_TIMESTAMP_DISJOINT_1409D4430
{
    unsigned long long Frequency;           // 0x00
    int Disjoint;                           // 0x08
};
struct Pool_1409D4430
{
    char aUnknown00[8];
    Vector_1409D4430<ID3D11Asynchronous_1409D4430*> aTimestamps;   // 0x08
    Vector_1409D4430<ID3D11Asynchronous_1409D4430*> aDisjoints;    // 0x20
};

// The results of occlusion queries, to be written to a buffer.
struct Element_1409E38C0
{
    Buffer_1409D4430* pBuffer;                    // 0x00
    unsigned int nOffset;                   // 0x08
    Vector_1409D4430<ID3D11Asynchronous_1409D4430*> aQueries;      // 0x10
};
void sub_00000001409E38C0(Element_1409E38C0* pBegin, Element_1409E38C0* pEnd);   // 0x00000001409E38C0

// The results of pairs of timestamps, to be written to a buffer.
struct Timestamps_1409D4430
{
    Pool_1409D4430* pPool;                        // 0x00
    Buffer_1409D4430* pBuffer;                    // 0x08
    unsigned int nIndex;                    // 0x10
    unsigned int nCount;                    // 0x14
    unsigned int nOffset;                   // 0x18
};
template <> inline void Vector_1409D4430<Element_1409E38C0>::clear()
{
    sub_00000001409E38C0(pItems, pItems + nCount);
    nCount = 0;
}
struct Fence_1409D4430
{
    char aUnknown00[0x18];
    Vector_1409D4430<Element_1409E38C0> aOcclusions;         // 0x18
    Vector_1409D4430<Timestamps_1409D4430> aTimestamps;            // 0x30
};

struct Renderer_1409D4AC0
{
    char aUnknown00[0x58];
    ID3D11Device_1409D4430* pDevice;              // 0x58

    Error_1409D5910 MakeResult(long hResult)
    {
        if (hResult == (long)0x887A0005)
            hResult = pDevice->GetDeviceRemovedReason();
        return MakeError_1409D5910(hResult);
    }
    Error_1409D5910 sub_00000001409A2A10(int nSeverity, const char* szFunction, Error_1409D5910 tError, const char* szFormat, ...);   // 0x00000001409A2A10
    void sub_00000001409D4430(Fence_1409D4430* pFence);
};
long sub_00000001409D4AC0(Renderer_1409D4AC0* pThis, void* pAsync, void* pData, unsigned int nDataSize, OneMember<long long> nTimeout);   // 0x00000001409D4AC0

// pm_dx11::Device::FinalizeFence: a fence has passed, so reads the results of the queries that wait for it into their
// buffers. Timestamps are turned into nanoseconds.
// 0x00000001409D4430
void Renderer_1409D4AC0::sub_00000001409D4430(Fence_1409D4430* pFence)
{
    const OneMember<long long> nForever = { 0x7FFFFFFFFFFFFFFF };
    for (Element_1409E38C0& tOcclusion : pFence->aOcclusions)
    {
        Vector_1409D4430<ID3D11Asynchronous_1409D4430*>& aQueries = tOcclusion.aQueries;
        unsigned long long* pResults = (unsigned long long*)tOcclusion.pBuffer->pMemory + (unsigned long long)tOcclusion.nOffset / 8;
        for (unsigned long long i = 0; i < aQueries.size(); ++i)
        {
            ID3D11Asynchronous_1409D4430* pQuery = aQueries[i];
            long hResult = sub_00000001409D4AC0(this, pQuery, pResults + i, pQuery->GetDataSize(), nForever);
            if (hResult != 0)
                sub_00000001409A2A10(2, "pm_dx11::Device::FinalizeFence", MakeResult(hResult), "Get Occlusion Query Failed");
        }
    }
    pFence->aOcclusions.clear();
    for (Timestamps_1409D4430& tTimestamps : pFence->aTimestamps)
    {
        D3D11_QUERY_DATA_TIMESTAMP_DISJOINT_1409D4430 tDisjoint = {};
        unsigned long long* pResults = (unsigned long long*)tTimestamps.pBuffer->pMemory + (unsigned long long)tTimestamps.nOffset / 8;
        for (unsigned int i = 0; i < tTimestamps.nCount; ++i)
        {
            const unsigned int nDisjoint = tTimestamps.nIndex + i;
            const unsigned int nQuery = nDisjoint * 2;
            const unsigned int nResult = i * 2;
            long hResult = sub_00000001409D4AC0(this, tTimestamps.pPool->aDisjoints[nDisjoint], &tDisjoint, sizeof(tDisjoint), nForever);
            if (hResult != 0)
            {
                sub_00000001409A2A10(2, "pm_dx11::Device::FinalizeFence", MakeResult(hResult), "Get Timestamp Disjoints Failed");
                continue;
            }
            hResult = sub_00000001409D4AC0(this, tTimestamps.pPool->aTimestamps[nQuery], &pResults[nResult], sizeof(unsigned long long), nForever);
            if (hResult != 0)
            {
                sub_00000001409A2A10(2, "pm_dx11::Device::FinalizeFence", MakeResult(hResult), "Get Timestamp Begin Failed");
                continue;
            }
            hResult = sub_00000001409D4AC0(this, tTimestamps.pPool->aTimestamps[nQuery + 1], &pResults[nResult + 1], sizeof(unsigned long long), nForever);
            if (hResult != 0)
            {
                sub_00000001409A2A10(2, "pm_dx11::Device::FinalizeFence", MakeResult(hResult), "Get Timestamp End Failed");
                continue;
            }
            if (tDisjoint.Disjoint)
            {
                pResults[nResult + 1] = 0;
                pResults[nResult] = 0;
            }
            else
            {
                pResults[nResult] = (unsigned long long)((double)pResults[nResult] * (1000000000.0 / (double)tDisjoint.Frequency));
                pResults[nResult + 1] = (unsigned long long)((double)pResults[nResult + 1] * (1000000000.0 / (double)tDisjoint.Frequency));
            }
        }
    }
    pFence->aTimestamps.nCount = 0;
}
