// 0x0000000140980680  lane 2r-djd1
// Initialises a stream-like object over a buffer: the cursor and start both point at the buffer, the position is
// cleared, and the method table is copied from the read-only default (whose first entry is this function).
struct Methods_140980680
{
    void* pfn[12];                              // 0x00
    int nReserved;                              // 0x60
    int nVersion;                               // 0x64
};
__declspec(align(16))
extern const Methods_140980680 g_000000014157E350;   // 0x000000014157E350

struct Stream_140980680
{
    void* pStart;                               // 0x00
    void* pCursor;                              // 0x08
    void* pEnd;                                 // 0x10
    int nPosition;                              // 0x18
    void* pContext;                             // 0x20
    Methods_140980680 tMethods;                 // 0x28
};

// 0x0000000140980680
void sub_0000000140980680(Stream_140980680* pStream, void* pBuffer, void* pEnd, void* pContext)
{
    pStream->nPosition = 0;
    pStream->pCursor = pBuffer;
    pStream->pEnd = pEnd;
    pStream->pStart = pBuffer;
    pStream->pContext = pContext;
    pStream->tMethods = g_000000014157E350;
}
