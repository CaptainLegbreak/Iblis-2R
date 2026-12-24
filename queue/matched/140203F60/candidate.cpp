#include <cstring>
// Loads one data table: compiles it from its .txt when the compile switch is on, otherwise reads its .bin (a record
// nCount followed by the records) and copies the records into the block the callback hands back for that nCount.
// D2R's form of Iblis-Codex DATATBLS_CompileTxt (0x006122F0, Source/D2Common/DATATBLS/DataTbls.cpp).
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Callback_140203F60
{
    virtual void Destroy(unsigned int nFlags);
    virtual void* Invoke(unsigned long long&& nRecords);
};

// A tagged small-buffer slot: the held callback is inline, or on the heap when bit 0 is set.
struct Function_140203F60
{
    Tagged14005F1C0 tTagged;      // 0x00

    Function_140203F60(const Function_140203F60& tOther);

    Callback_140203F60* Get()
    {
        return tTagged.bHeap ? (Callback_140203F60*)(tTagged.nValue & ~1ull) : (Callback_140203F60*)&tTagged;
    }

    void* operator()(unsigned long long nRecords)
    {
        return Get()->Invoke(static_cast<unsigned long long&&>(nRecords));
    }

    ~Function_140203F60()
    {
        Callback_140203F60* pHeld = Get();
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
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
struct InlineBuffer_140203F60 : Buffer
{
    char aInline[N];
    InlineBuffer_140203F60()
    {
        pData = aInline;
        nCount = 0;
        nCapacity = 0x8000000000000000ull | N;
    }
};

struct TxtReader_140760C70;

extern unsigned char g_0000000141C78730;   // 0x0000000141C78730
void sub_00000001401F84B0(unsigned char, const char*, Buffer*);   // 0x00000001401F84B0
void sub_0000000140B4CC80(char* pDest, unsigned long long nCapacity, const char* pSource, unsigned long long nLimit, const char* szExtension);   // 0x0000000140B4CC80
TxtReader_140760C70* sub_0000000140760C70(Buffer* pBuffer);   // 0x0000000140760C70
void sub_0000000140203D60(unsigned char nVersion, TxtReader_140760C70** ppReader, void* pFields, void* pArg, unsigned long long nRecordSize, Function_140203F60& tCallback, unsigned char nVersion2);   // 0x0000000140203D60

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
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

// 0x0000000140203F60
void sub_0000000140203F60(unsigned char nVersion, const char* szTxtName, const char* szBinName, void* pFields, void* pArg, unsigned long long nRecordSize, Function_140203F60 tCallback)
{
    char szPath[0x30C];
    if (g_0000000141C78730)
    {
        sub_0000000140B4CC80(szPath, sizeof(szPath), szTxtName, FindExtension(szTxtName) - szTxtName, ".txt");
        Buffer tBuffer;
        sub_00000001401F84B0(nVersion, szPath, &tBuffer);
        TxtReader_140760C70* pReader = sub_0000000140760C70(&tBuffer);
        sub_0000000140203D60(nVersion, &pReader, pFields, pArg, nRecordSize, tCallback, nVersion);
        if ((tBuffer.nCapacity & 0x8000000000000000ull) == 0)
            sub_0000000140B3AC60()->Free(tBuffer.pData);
    }
    else if (*szBinName)
    {
        sub_0000000140B4CC80(szPath, sizeof(szPath), szBinName, FindExtension(szBinName) - szBinName, ".bin");
        InlineBuffer_140203F60<0x2000> tBuffer;
        sub_00000001401F84B0(nVersion, szPath, &tBuffer);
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
