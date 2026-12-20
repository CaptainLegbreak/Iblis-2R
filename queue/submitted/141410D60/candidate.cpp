// Parses a message with two string fields (1 and 2); any other tag goes to the unknown-field text.
struct CodedInput_14122C5C0
{
    void* pUnk00;                       // 0x00
    unsigned char* pCur;                // 0x08
    unsigned char* pEnd;                // 0x10
    int nTotalBytesRead;                // 0x18
    char pad1C[0x4];
    unsigned int nLastTag;              // 0x20
    bool bLegitimateEnd;                // 0x24
    char pad25[0x3];
    int nCurrentLimit;                  // 0x28
    int nBufferSizeAfterLimit;          // 0x2C
};

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct ProtoString_1413B9650
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    ProtoString_1413B9650()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }
};
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

__forceinline ProtoString_1413B9650* NewString()
{
    void* pMem = GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10);
    if (pMem == nullptr)
        return nullptr;
    return new (pMem) ProtoString_1413B9650();
}
// the string output stream's function table
extern const void* const g_00000001417708F0[];   // 0x00000001417708F0

typedef bool (*OutputNext_1413D2BF0)(void* pStream, void** ppData, int* pSize);
typedef void (*OutputBackUp_1413D2BF0)(void* pStream, int nCount);

struct StringOutput_1413D2BF0
{
    const void* const* pVtbl;
    void* pTarget;
};

struct CodedOutput_1413D2BF0
{
    StringOutput_1413D2BF0* pOutput;    // 0x00
    unsigned char* pBuffer;             // 0x08
    int nBufferSize;                    // 0x10
    int nTotalBytes;                    // 0x14
    bool bHadError;                     // 0x18
    bool bAliasing;                     // 0x19

    CodedOutput_1413D2BF0(StringOutput_1413D2BF0* pStream)
        : pOutput(pStream), pBuffer(nullptr), nBufferSize(0), nTotalBytes(0), bHadError(false), bAliasing(false)
    {
        Refresh();
        bHadError = false;
    }
    ~CodedOutput_1413D2BF0()
    {
        if (nBufferSize > 0)
            ((OutputBackUp_1413D2BF0)pOutput->pVtbl[2])(pOutput, nBufferSize);
    }
    void Refresh()
    {
        void* pData;
        OutputNext_1413D2BF0 pfNext = (OutputNext_1413D2BF0)pOutput->pVtbl[1];
        if (pfNext(pOutput, &pData, &nBufferSize))
        {
            pBuffer = (unsigned char*)pData;
            nTotalBytes += nBufferSize;
        }
        else
        {
            pBuffer = nullptr;
            nBufferSize = 0;
        }
    }
};

struct Message_1413D2BF0
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    char pad10[0x20];
    unsigned int aHasBits[1];           // 0x30
    char pad34[0x4];
    ProtoString_1413B9650* pFirst;      // 0x38
    ProtoString_1413B9650* pSecond;     // 0x40
};

unsigned int sub_0000000140A6B080(CodedInput_14122C5C0* pInput);   // 0x0000000140A6B080
bool sub_0000000140A7C0B0(CodedInput_14122C5C0* pInput, unsigned int nTag, CodedOutput_1413D2BF0* pUnknown);   // 0x0000000140A7C0B0
bool sub_0000000140A7CB80(CodedInput_14122C5C0* pInput, ProtoString_1413B9650* pValue);   // 0x0000000140A7CB80
bool sub_0000000140A7CC30(CodedInput_14122C5C0* pInput, ProtoString_1413B9650* pValue);   // 0x0000000140A7CC30

// 0x0000000141410D60
bool sub_0000000141410D60(Message_1413D2BF0* pThis, CodedInput_14122C5C0* pInput)
{
    StringOutput_1413D2BF0 tUnknownString;
    tUnknownString.pVtbl = g_00000001417708F0;
    tUnknownString.pTarget = &pThis->pMetadata;
    CodedOutput_1413D2BF0 tUnknown(&tUnknownString);
    for (;;)
    {
        unsigned int nTag;
        if (pInput->pCur < pInput->pEnd && static_cast<signed char>(*pInput->pCur) > 0)
        {
            nTag = *pInput->pCur;
            pInput->nLastTag = nTag;
            ++pInput->pCur;
        }
        else
        {
            nTag = pInput->nLastTag = sub_0000000140A6B080(pInput);
            if (nTag - 1 >= 0x7F)
                goto handle_unusual;
        }
        switch ((int)(nTag >> 3))
        {
        case 1:
            if (nTag == 10)
            {
                pThis->aHasBits[0] |= 1;
                if (pThis->pFirst == g_0000000141DEAF58)
                    pThis->pFirst = NewString();
                if (!sub_0000000140A7CB80(pInput, pThis->pFirst))
                    return false;
            }
            else
                goto handle_unusual;
            if (pInput->pCur < pInput->pEnd && *pInput->pCur == 18)
            {
                ++pInput->pCur;
                goto parse_second;
            }
            break;
        case 2:
            if (nTag == 18)
            {
            parse_second:
                pThis->aHasBits[0] |= 2;
                if (pThis->pSecond == g_0000000141DEAF58)
                    pThis->pSecond = NewString();
                if (!sub_0000000140A7CC30(pInput, pThis->pSecond))
                    return false;
            }
            else
                goto handle_unusual;
            if (pInput->pCur == pInput->pEnd && (pInput->nBufferSizeAfterLimit != 0 || pInput->nTotalBytesRead == pInput->nCurrentLimit))
            {
                pInput->nLastTag = 0;
                pInput->bLegitimateEnd = true;
                return true;
            }
            break;
        default:
        handle_unusual:
            if (nTag == 0 || (nTag & 7) == 4)
                return true;
            if (!sub_0000000140A7C0B0(pInput, nTag, &tUnknown))
                return false;
            break;
        }
    }
}
