// 0x00000001409F3290  lane 2r-djd1
// Initialises a stream-like object over a buffer: the cursor and start both point at the buffer, the position is
// cleared, and the method table is copied from the read-only default (whose first entry is this function).
struct Methods_1409F3290
{
    void* pfn[12];                              // 0x00
    int nReserved;                              // 0x60
    int nVersion;                               // 0x64
};
__declspec(align(16))
extern const Methods_1409F3290 g_00000001416601E0;   // 0x00000001416601E0

struct Stream_1409F3290
{
    void* pStart;                               // 0x00
    void* pCursor;                              // 0x08
    void* pEnd;                                 // 0x10
    int nPosition;                              // 0x18
    void* pContext;                             // 0x20
    Methods_1409F3290 tMethods;                 // 0x28
};

// 0x00000001409F3290
void sub_00000001409F3290(Stream_1409F3290* pStream, void* pBuffer, void* pEnd, void* pContext)
{
    pStream->nPosition = 0;
    pStream->pCursor = pBuffer;
    pStream->pEnd = pEnd;
    pStream->pStart = pBuffer;
    pStream->pContext = pContext;
    pStream->tMethods = g_00000001416601E0;
}
