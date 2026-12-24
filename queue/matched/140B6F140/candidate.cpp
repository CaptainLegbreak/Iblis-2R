#include "D2R/Allocator.h"
typedef struct _iobuf FILE;
extern "C" int fclose(FILE* pStream);

extern const char g_000000014169D738[];   // 0x000000014169D738

struct File_140B6F140
{
    const void* pVtbl;                      // 0x00
    FILE* pFile;                            // 0x08
};

// Scalar deleting destructor: closes the file, then frees through the default allocator when bit 0 is set.
// 0x0000000140B6F140
File_140B6F140* sub_0000000140B6F140(File_140B6F140* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_000000014169D738;
    if (pThis->pFile)
    {
        fclose(pThis->pFile);
        pThis->pFile = 0;
    }
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
