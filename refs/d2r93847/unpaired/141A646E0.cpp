// D2R-only: appends nSize bytes at the write cursor and advances it. Written from the disassembly.

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

// 0x0000000141A646E0
void sub_0000000141A646E0(int nSize, const void* pSrc, char** ppCursor)
{
    memcpy(*ppCursor, pSrc, nSize);
    *ppCursor += nSize;
}
