// Formats text into a new string: measures it with a counting writer, formats into a scratch buffer, then builds the
// string from the buffer. A null format gives an empty string.
typedef char* Args_14146F0F0;
extern "C" void __cdecl __va_start(Args_14146F0F0* pArgs, ...);

struct CountingWriter_140B4C700
{
    void** pVtbl;                   // 0x00
    char* pBegin;                   // 0x08
    char* pCursor;                  // 0x10
    unsigned long long nCapacity;   // 0x18
    unsigned long long nCount;      // 0x20
};
extern void* g_000000014169BD68[];   // 0x000000014169BD68
struct BufferWriter_140B474D0;
void sub_0000000140B47700(const char* szFormat, void* pArgs, void* pLocale, BufferWriter_140B474D0* pBuffer);   // 0x0000000140B47700
int sub_0000000140B4C700(char* szBuffer, unsigned long long nSize, const char* szFormat, void* pArgs);   // 0x0000000140B4C700

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}

// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_14146F0F0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18
};
// builds the string from a range (library code)
void sub_0000000140A38430(String_14146F0F0* pString, const char* pBegin, const char* pEnd);

// 0x000000014146F0F0
String_14146F0F0 sub_000000014146F0F0(const char* szFormat, ...)
{
    String_14146F0F0 tResult;
    char* pBuffer = nullptr;
    if (!szFormat)
    {
        tResult.nSize = 0;
        tResult.pData = tResult.aBuffer;
        tResult.nCapacity = 15;
        tResult.bNotOwned = 1;
        tResult.pData[0] = 0;
        return tResult;
    }

    Args_14146F0F0 args = (Args_14146F0F0)(&szFormat + 1);
    CountingWriter_140B4C700 writer;
    writer.pVtbl = g_000000014169BD68;
    writer.pBegin = nullptr;
    writer.pCursor = nullptr;
    writer.nCapacity = 0;
    writer.nCount = 0;
    sub_0000000140B47700(szFormat, args, nullptr, (BufferWriter_140B474D0*)&writer);
    if (writer.nCapacity != 0)
    {
        char* pEnd;
        if (writer.nCount >= writer.nCapacity)
            pEnd = writer.pBegin + writer.nCapacity - 1;
        else
            pEnd = writer.pCursor;
        *pEnd = 0;
    }
    long long nSize = (int)writer.nCount + 1;
    pBuffer = (char*)GetAllocator()->Allocate(nSize ? nSize : 1, 0x10);
    sub_0000000140B4C700(pBuffer, nSize, szFormat, args);
    sub_0000000140A38430(&tResult, pBuffer, pBuffer + nSize - 1);
    if (pBuffer)
        GetAllocator()->Free(pBuffer);
    return tResult;
}
