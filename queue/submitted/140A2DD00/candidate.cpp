// 0x0000000140A2DD00  formats a message into a 1 KB stack buffer and passes the text, with its terminator, to
// the owner's output object.

struct BufferWriter_140BC1810
{
    void** pVtbl;                   // 0x00
    char* pBegin;                   // 0x08
    char* pCursor;                  // 0x10
    unsigned long long nCapacity;   // 0x18
};

extern void* g_0000000141789030[];   // 0x0000000141789030

void sub_0000000140BC1A40(const char* szFormat, void* pArgs, void* pLocale, BufferWriter_140BC1810* pBuffer);   // 0x0000000140BC1A40

#define PV8(n) virtual void v##n##0() = 0; virtual void v##n##1() = 0; virtual void v##n##2() = 0; virtual void v##n##3() = 0; \
               virtual void v##n##4() = 0; virtual void v##n##5() = 0; virtual void v##n##6() = 0; virtual void v##n##7() = 0;
struct Output_140A2DD00
{
    PV8(0) PV8(1) PV8(2) PV8(3) PV8(4) PV8(5) PV8(6)
    virtual void Write(int nChannel, const char* szText, int nSize) = 0;   // 0x1C0
};

struct Owner_140A2DD00
{
    char pad0x00[0x10];
    Output_140A2DD00* pOutput;      // 0x10
};

// 0x0000000140A2DD00
void sub_0000000140A2DD00(Owner_140A2DD00* pOwner, int nUnused, const char* szFormat, void* pArgs)
{
    char szText[0x400];
    int nLength;
    if (szFormat != nullptr)
    {
        BufferWriter_140BC1810 buffer;
        buffer.pVtbl = g_0000000141789030;
        buffer.pBegin = szText;
        buffer.pCursor = szText;
        buffer.nCapacity = sizeof(szText);
        sub_0000000140BC1A40(szFormat, pArgs, nullptr, &buffer);
        unsigned long long nSize = buffer.pCursor - buffer.pBegin;
        char* pEnd = buffer.pCursor;
        if (nSize >= buffer.nCapacity)
        {
            pEnd = buffer.pBegin + buffer.nCapacity - 1;
            nSize = buffer.nCapacity - 1;
        }
        *pEnd = 0;
        nLength = (int)nSize;
    }
    else
    {
        nLength = -1;
    }
    pOwner->pOutput->Write(1, szText, nLength + 1);
}
