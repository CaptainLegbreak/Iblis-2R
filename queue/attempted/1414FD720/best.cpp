// Formats text into a new string: measures it with a counting writer, formats into a scratch buffer, then builds the
// string from the buffer. A null format gives an empty string.
typedef char* Args_1414FD720;
extern "C" void __cdecl __va_start(Args_1414FD720* pArgs, ...);

struct CountingWriter_140BC6AA0
{
    void** pVtbl;                   // 0x00
    char* pBegin;                   // 0x08
    char* pCursor;                  // 0x10
    unsigned long long nCapacity;   // 0x18
    unsigned long long nCount;      // 0x20
};
extern void* g_0000000141789010[];   // 0x0000000141789010
struct BufferWriter_140BC1810;
void sub_0000000140BC1A40(const char* szFormat, void* pArgs, void* pLocale, BufferWriter_140BC1810* pBuffer);   // 0x0000000140BC1A40
int sub_0000000140BC6AA0(char* szBuffer, unsigned long long nSize, const char* szFormat, void* pArgs);   // 0x0000000140BC6AA0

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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_1414FD720
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18
};
// builds the string from a range (library code)
void sub_0000000140AB2220(String_1414FD720* pString, const char* pBegin, const char* pEnd);

// 0x00000001414FD720
String_1414FD720 sub_00000001414FD720(const char* szFormat, ...)
{
    String_1414FD720 tResult;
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

    Args_1414FD720 args = (Args_1414FD720)(&szFormat + 1);
    CountingWriter_140BC6AA0 writer;
    writer.pVtbl = g_0000000141789010;
    writer.pBegin = nullptr;
    writer.pCursor = nullptr;
    writer.nCapacity = 0;
    writer.nCount = 0;
    sub_0000000140BC1A40(szFormat, args, nullptr, (BufferWriter_140BC1810*)&writer);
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
    sub_0000000140BC6AA0(pBuffer, nSize, szFormat, args);
    sub_0000000140AB2220(&tResult, pBuffer, pBuffer + nSize - 1);
    if (pBuffer)
        GetAllocator()->Free(pBuffer);
    return tResult;
}
