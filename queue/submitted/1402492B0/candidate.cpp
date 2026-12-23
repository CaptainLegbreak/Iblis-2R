#include <cstring>
// Loads one data table: compiles it from its .txt when the compile switch is on, otherwise reads its .bin (a record
// nCount followed by the records) and copies the records into the block the callback hands back for that nCount.
// D2R's form of Iblis-Codex DATATBLS_CompileTxt (0x006122F0, Source/D2Common/DATATBLS/DataTbls.cpp).
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Callback_1402492B0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void* Invoke(unsigned long long&& nRecords);
};

// A tagged small-buffer slot: the held callback is inline, or on the heap when bit 0 is set.
struct Function_1402492B0
{
    Tagged14005F1C0 tTagged;      // 0x00

    Function_1402492B0(const Function_1402492B0& tOther);

    Callback_1402492B0* Get()
    {
        return tTagged.bHeap ? (Callback_1402492B0*)(tTagged.nValue & ~1ull) : (Callback_1402492B0*)&tTagged;
    }

    void* operator()(unsigned long long nRecords)
    {
        return Get()->Invoke(static_cast<unsigned long long&&>(nRecords));
    }

    ~Function_1402492B0()
    {
        Callback_1402492B0* pHeld = Get();
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

// A byte buffer; the nCapacity's top bit marks storage it doesn't own.
struct Buffer
{
    char* pData;                    // 0x00
    unsigned long long nCount;       // 0x08
    unsigned long long nCapacity;    // 0x10
    Buffer() : pData(nullptr), nCount(0), nCapacity(0) {}
};

template <unsigned long long N>
struct InlineBuffer_1402492B0 : Buffer
{
    char aInline[N];
    InlineBuffer_1402492B0()
    {
        pData = aInline;
        nCount = 0;
        nCapacity = 0x8000000000000000ull | N;
    }
};

struct TxtReader_1407D1BB0;

extern unsigned char g_0000000141D67941;   // 0x0000000141D67941
void sub_000000014023D5F0(unsigned char, const char*, Buffer*);   // 0x000000014023D5F0
void sub_0000000140BC70F0(char* pDest, unsigned long long nCapacity, const char* pSource, unsigned long long nLimit, const char* szExtension);   // 0x0000000140BC70F0
TxtReader_1407D1BB0* sub_00000001407D1BB0(Buffer* pBuffer);   // 0x00000001407D1BB0
void sub_00000001402490B0(unsigned char nVersion, TxtReader_1407D1BB0** ppReader, void* pFields, void* pArg, unsigned long long nRecordSize, Function_1402492B0& tCallback, unsigned char nVersion2);   // 0x00000001402490B0

// The end of a path without its extension: the last dot after the last slash that isn't the name's first character.
static __forceinline const char* FindExtension(const char* szPath)
{
    const char* pDot = nullptr;
    bool bStart = true;
    for (; *szPath; ++szPath)
    {
        if (*szPath == '/' || *szPath == '\\')
        {
            pDot = nullptr;
            bStart = true;
        }
        else if (*szPath == '.' && !bStart)
            pDot = szPath;
        else
            bStart = false;
    }
    return pDot ? pDot : szPath;
}

static __forceinline void FreeBuffer(Buffer& tBuffer)
{
    if ((tBuffer.nCapacity & 0x8000000000000000ull) == 0)
    {
        void* pMemory = tBuffer.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

// 0x00000001402492B0
void sub_00000001402492B0(unsigned char nVersion, const char* szTxtName, const char* szBinName, void* pFields, void* pArg, unsigned long long nRecordSize, Function_1402492B0 tCallback)
{
    char szPath[0x30C];
    if (g_0000000141D67941)
    {
        sub_0000000140BC70F0(szPath, sizeof(szPath), szTxtName, FindExtension(szTxtName) - szTxtName, ".txt");
        Buffer tBuffer;
        sub_000000014023D5F0(nVersion, szPath, &tBuffer);
        TxtReader_1407D1BB0* pReader = sub_00000001407D1BB0(&tBuffer);
        sub_00000001402490B0(nVersion, &pReader, pFields, pArg, nRecordSize, tCallback, nVersion);
        if ((tBuffer.nCapacity & 0x8000000000000000ull) == 0)
            sub_0000000140BB4BD0()->Free(tBuffer.pData);
    }
    else if (*szBinName)
    {
        sub_0000000140BC70F0(szPath, sizeof(szPath), szBinName, FindExtension(szBinName) - szBinName, ".bin");
        InlineBuffer_1402492B0<0x2000> tBuffer;
        sub_000000014023D5F0(nVersion, szPath, &tBuffer);
        unsigned long long nSize = tBuffer.nCount;
        if (nSize >= 4 && (nSize -= 4) != 0 && nSize % nRecordSize == 0)
        {
            unsigned int nRecords = *(unsigned int*)tBuffer.pData;
            if (nSize / nRecordSize == nRecords)
            {
                void* pRecords = tCallback(nRecords);
                if (nRecords && pRecords)
                    memcpy(pRecords, tBuffer.pData + 4, nSize);
            }
        }
        FreeBuffer(tBuffer);
    }
}
