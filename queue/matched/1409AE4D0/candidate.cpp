#include "D2R/Allocator.h"
struct HINSTANCE__ { int unused; };
extern "C" __declspec(dllimport) int FreeLibrary(HINSTANCE__* hLibModule);

struct Library_1409AE4D0
{
    const void* pVtbl;              // 0x00
    char unk0x08[0x20];
    HINSTANCE__* hModule;           // 0x28
};

void sub_00000001409AE550(Library_1409AE4D0* pThis);   // 0x00000001409AE550
// iblis: differs the base destructor takes the same object, seen here as the derived library wrapper
extern const char g_0000000141679968[];   // 0x0000000141679968

// Scalar deleting destructor: frees the loaded module, runs the base destructor, and frees the object when asked.
// 0x00000001409AE4D0
Library_1409AE4D0* sub_00000001409AE4D0(Library_1409AE4D0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141679968;
    if (pThis->hModule)
        FreeLibrary(pThis->hModule);
    sub_00000001409AE550(pThis);
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
