#include "D2R/Allocator.h"
struct HINSTANCE__ { int unused; };
extern "C" __declspec(dllimport) int FreeLibrary(HINSTANCE__* hLibModule);

struct Library_140A210E0
{
    const void* pVtbl;              // 0x00
    char unk0x08[0x20];
    HINSTANCE__* hModule;           // 0x28
};

void sub_0000000140A21160(Library_140A210E0* pThis);   // 0x0000000140A21160
// iblis: differs the base destructor takes the same object, seen here as the derived library wrapper
extern const char g_0000000141766A90[];   // 0x0000000141766A90

// Scalar deleting destructor: frees the loaded module, runs the base destructor, and frees the object when asked.
// 0x0000000140A210E0
Library_140A210E0* sub_0000000140A210E0(Library_140A210E0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141766A90;
    if (pThis->hModule)
        FreeLibrary(pThis->hModule);
    sub_0000000140A21160(pThis);
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
