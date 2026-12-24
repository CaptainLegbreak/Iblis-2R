// Parses a message with two string fields (1 and 2); any other tag goes to the unknown-field text.
struct CodedInput_1411A7D50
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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct ProtoString_14132B2C0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    ProtoString_14132B2C0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }
};
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

__forceinline ProtoString_14132B2C0* NewString()
{
    void* pMem = GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10);
    if (pMem == nullptr)
        return nullptr;
    return new (pMem) ProtoString_14132B2C0();
}
// the string output stream's function table
extern const void* const g_00000001416836C0[];   // 0x00000001416836C0

typedef bool (*OutputNext_141344420)(void* pStream, void** ppData, int* pSize);
typedef void (*OutputBackUp_141344420)(void* pStream, int nCount);

struct StringOutput_141344420
{
    const void* const* pVtbl;
    void* pTarget;
};

struct CodedOutput_141344420
{
    StringOutput_141344420* pOutput;    // 0x00
    unsigned char* pBuffer;             // 0x08
    int nBufferSize;                    // 0x10
    int nTotalBytes;                    // 0x14
    bool bHadError;                     // 0x18
    bool bAliasing;                     // 0x19

    CodedOutput_141344420(StringOutput_141344420* pStream)
        : pOutput(pStream), pBuffer(nullptr), nBufferSize(0), nTotalBytes(0), bHadError(false), bAliasing(false)
    {
        Refresh();
        bHadError = false;
    }
    ~CodedOutput_141344420()
    {
        if (nBufferSize > 0)
            ((OutputBackUp_141344420)pOutput->pVtbl[2])(pOutput, nBufferSize);
    }
    void Refresh()
    {
        void* pData;
        OutputNext_141344420 pfNext = (OutputNext_141344420)pOutput->pVtbl[1];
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

struct Message_141344420
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    char pad10[0x20];
    unsigned int aHasBits[1];           // 0x30
    char pad34[0x4];
    ProtoString_14132B2C0* pFirst;      // 0x38
    ProtoString_14132B2C0* pSecond;     // 0x40
};

unsigned int sub_00000001409F1370(CodedInput_1411A7D50* pInput);   // 0x00000001409F1370
bool sub_0000000140A023A0(CodedInput_1411A7D50* pInput, unsigned int nTag, CodedOutput_141344420* pUnknown);   // 0x0000000140A023A0
bool sub_0000000140A02E70(CodedInput_1411A7D50* pInput, ProtoString_14132B2C0* pValue);   // 0x0000000140A02E70
bool sub_0000000140A02F20(CodedInput_1411A7D50* pInput, ProtoString_14132B2C0* pValue);   // 0x0000000140A02F20

// 0x0000000141381F40
bool sub_0000000141381F40(Message_141344420* pThis, CodedInput_1411A7D50* pInput)
{
    StringOutput_141344420 tUnknownString;
    tUnknownString.pVtbl = g_00000001416836C0;
    tUnknownString.pTarget = &pThis->pMetadata;
    CodedOutput_141344420 tUnknown(&tUnknownString);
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
            nTag = pInput->nLastTag = sub_00000001409F1370(pInput);
            if (nTag - 1 >= 0x7F)
                goto handle_unusual;
        }
        switch ((int)(nTag >> 3))
        {
        case 1:
            if (nTag == 10)
            {
                pThis->aHasBits[0] |= 1;
                if (pThis->pFirst == g_0000000141CFBD30)
                    pThis->pFirst = NewString();
                if (!sub_0000000140A02E70(pInput, pThis->pFirst))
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
                if (pThis->pSecond == g_0000000141CFBD30)
                    pThis->pSecond = NewString();
                if (!sub_0000000140A02F20(pInput, pThis->pSecond))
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
            if (!sub_0000000140A023A0(pInput, nTag, &tUnknown))
                return false;
            break;
        }
    }
}
