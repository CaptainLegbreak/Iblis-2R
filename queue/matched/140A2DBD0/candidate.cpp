// 0x0000000140A2DBD0  formats a message into a 1 KB stack buffer and passes the text, with its terminator, to
// the owner's output object and, when a capture is attached, to its marker call, reporting an error result.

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
struct Output_140A2DBD0
{
    PV8(0) PV8(1) PV8(2) PV8(3) PV8(4) PV8(5) PV8(6)
    virtual void v70() = 0;
    virtual void Write(int nChannel, const char* szText, int nSize) = 0;   // 0x1C8
};

struct sub_0000000140A15620Strc;
void sub_0000000140A5EE70(sub_0000000140A15620Strc* p, unsigned result);   // 0x0000000140A5EE70

struct Context_140A2DBD0
{
    char pad0x000[0xB88];
    unsigned char nFlags;           // 0xB88
    char pad0xB89[0xBA0 - 0xB89];
    unsigned int (*pfnSetMarker)(void* pHandle, const char* szText, int nReserved);   // 0xBA0
    char pad0xBA8[0xCA8 - 0xBA8];
    char tErrors[0xD40 - 0xCA8];    // 0xCA8
    void* pCapture;                 // 0xD40
};

struct Owner_140A2DBD0
{
    char pad0x00[0x08];
    Context_140A2DBD0* pContext;    // 0x08
    Output_140A2DBD0* pOutput;      // 0x10
    char pad0x18[0x28];
    void* pHandle;                  // 0x40
};

// 0x0000000140A2DBD0
void sub_0000000140A2DBD0(Owner_140A2DBD0* pOwner, int nUnused, const char* szFormat, void* pArgs)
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
    Context_140A2DBD0* pContext = pOwner->pContext;
    if (pContext->pCapture && (pContext->nFlags & 1))
    {
        unsigned int nResult = pContext->pfnSetMarker(pOwner->pHandle, szText, 0);
        if ((nResult & 0xFFF00000) == 0xBAD00000)
            sub_0000000140A5EE70((sub_0000000140A15620Strc*)pContext->tErrors, nResult);
    }
}
