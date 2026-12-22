typedef char* va_list_1400B07D0;
extern "C" void __cdecl __va_start(va_list_1400B07D0*, ...);
#pragma intrinsic(__va_start)

void* sub_00000001400AF7B0();   // 0x00000001400AF7B0

struct CountingWriter_1400B07D0
{
    void** pVtbl;                   // 0x00
    char* pBegin;                   // 0x08
    char* pCursor;                  // 0x10
    unsigned long long nCapacity;   // 0x18
    unsigned long long nCount;      // 0x20
};

extern void* g_0000000141789010[];   // 0x0000000141789010

struct BufferWriter_140BC1810;
void sub_0000000140BC1A40(const char* szFormat, void* pArgs, bool bFlag, BufferWriter_140BC1810* pBuffer);   // 0x0000000140BC1A40
// iblis: differs the verified declaration types the third argument as a pointer; this caller passes a one-byte flag (mov r8b,1)
int sub_0000000140BC1810(char* pBuffer, unsigned long long nSize, const char* pFormat, void* pArgs);   // 0x0000000140BC1810
void sub_00000001400B03B0(char* szText, int nFlags);   // 0x00000001400B03B0

struct Allocator_1400B07D0;
struct AllocatorTable_1400B07D0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(Allocator_1400B07D0* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(Allocator_1400B07D0* pThis, void* pMemory);   // 0x20
};
struct Allocator_1400B07D0
{
    AllocatorTable_1400B07D0* pTable;
    void Free(void* pMemory);
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// vsnprintf through a counting writer: the full formatted length, or -1 when the format is missing.
inline int FormatV_1400B07D0(char* szBuffer, unsigned long long nCapacity, const char* szFormat, va_list_1400B07D0 pArgs)
{
    if (szFormat != nullptr)
    {
        CountingWriter_1400B07D0 writer;
        writer.pBegin = szBuffer;
        writer.pVtbl = g_0000000141789010;
        writer.pCursor = szBuffer;
        writer.nCapacity = nCapacity;
        writer.nCount = 0;
        sub_0000000140BC1A40(szFormat, pArgs, true, (BufferWriter_140BC1810*)&writer);
        if (writer.nCapacity != 0)
        {
            if (writer.nCount >= writer.nCapacity)
            {
                char* pEnd = writer.pBegin + writer.nCapacity - 1;
                *pEnd = 0;
                return (int)writer.nCount;
            }
            *writer.pCursor = 0;
        }
        return (int)writer.nCount;
    }
    return -1;
}

// When logging is on, formats the message into a block of its exact size and prints it.
// 0x00000001400B07D0
void sub_00000001400B07D0(const char* szFormat, ...)
{
    if (!*(char*)sub_00000001400AF7B0())
        return;
    va_list_1400B07D0 pArgs;
    __va_start(&pArgs, szFormat);
    int nLength = FormatV_1400B07D0(nullptr, 0, szFormat, pArgs);
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
        (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
    long long nSize = nLength + 1;
    char* szText = (char*)pfnAllocate(pAllocator, nSize, 0x10);
    sub_0000000140BC1810(szText, nSize, szFormat, pArgs);
    sub_00000001400B03B0(szText, 1);
    sub_0000000140BB4BD0()->Free(szText);
}
