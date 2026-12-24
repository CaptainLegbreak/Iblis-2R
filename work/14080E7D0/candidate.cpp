// 0x000000014080E7D0

typedef void* (*AllocHook_14080E7D0)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
typedef void (*FreeHook_14080E7D0)(void* pMemory, int nFlags);
extern AllocHook_14080E7D0 g_0000000141DE7268;   // 0x0000000141DE7268
extern FreeHook_14080E7D0 g_0000000141DE7278;    // 0x0000000141DE7278

void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
void sub_0000000140806280(unsigned int* pFlags, const char* szFormat, ...);   // 0x0000000140806280

struct Stream_14080E7D0;
struct StreamVtable_14080E7D0
{
    void* pSlot00;
    unsigned long long (*Read)(Stream_14080E7D0* pStream, char* pBuffer, unsigned int nSize);   // 0x08
    void* pSlot10;
    unsigned int (*GetPos)(Stream_14080E7D0* pStream);   // 0x18
    void* pSlot20[2];
    unsigned long long (*GetSize)(Stream_14080E7D0* pStream);   // 0x30
};
struct Stream_14080E7D0
{
    StreamVtable_14080E7D0* pVtbl;   // 0x00
};

bool sub_000000014080EAB0(Stream_14080E7D0* pStream, char* pText, unsigned int nLength, unsigned int* pOut,
    void* p2, void* p3, unsigned int* pFlags);   // 0x000000014080EAB0

// 0x000000014080E7D0
bool sub_000000014080E7D0(void* pUnused, void* p2, void* p3, Stream_14080E7D0* pStream, unsigned int* pFlags)
{
    unsigned long long nSize = pStream->pVtbl->GetSize(pStream);
    unsigned int nLength = (unsigned int)(nSize - pStream->pVtbl->GetPos(pStream));
    unsigned long long nAlloc = nLength + 1;
    if (!nAlloc)
        return false;
    char* pText = (char*)(g_0000000141DE7268 ? g_0000000141DE7268(nAlloc, 0x10, 0)
                                              : sub_00000001407E2F70(nAlloc, 0x10, 0));
    if (!pText)
        return false;
    if (pStream->pVtbl->Read(pStream, pText, nLength) != nLength)
    {
        sub_0000000140806280(pFlags, "Text loader: Failed reading input stream");
        if (g_0000000141DE7278)
            g_0000000141DE7278(pText, 0);
        else
            sub_00000001407E3030(pText, 0);
        return false;
    }
    pText[nLength] = 0;
    unsigned int nOut = 0;
    bool bResult = sub_000000014080EAB0(nullptr, pText, nLength, &nOut, p2, p3, pFlags);
    if (g_0000000141DE7278)
        g_0000000141DE7278(pText, 0);
    else
        sub_00000001407E3030(pText, 0);
    return bResult;
}
