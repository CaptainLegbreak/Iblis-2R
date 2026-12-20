// Creates a PKMM file object, initialises it from the three arguments through its virtual Init, and returns a
// reference to it (null when the allocation or Init fails).
#include <intrin.h>
#include <new>

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x00000001407E2F70

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern const char g_00000001417BD0B8[];   // 0x00000001417BD0B8
extern int g_0000000141F64F2C;            // 0x0000000141F64F2C

struct PkmmFile_1410D9600;

struct PkmmFileVtbl_1410D9360
{
    void (*pfnDestroy)(PkmmFile_1410D9600* pThis, int nFlags);                  // 0x00
    void* pfnLoad;                                                              // 0x08
    bool (*pfnInit)(PkmmFile_1410D9600* pThis, void* p1, void* p2, void* p3);   // 0x10
};

struct Block_1410D9360
{
    void* p0;           // 0x00
    void* p8;           // 0x08
    int n10;            // 0x10
    int n14;            // 0x14

    Block_1410D9360() : p0(nullptr), p8(nullptr), n10(0), n14(0) {}
};

struct PkmmFile_1410D9600
{
    const PkmmFileVtbl_1410D9360* pVtbl;    // 0x00
    volatile long nRefs;                    // 0x08
    int unk0x0C;                            // 0x0C
    int nVersion;                           // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    Block_1410D9360 tBlock30;               // 0x30
    Block_1410D9360 tBlock48;               // 0x48
    Block_1410D9360 tBlock60;               // 0x60
    Block_1410D9360 tBlock78;               // 0x78
};

struct Ref_1410D9360
{
    PkmmFile_1410D9600* p;

    Ref_1410D9360() : p(nullptr) {}
    Ref_1410D9360(PkmmFile_1410D9600* pFile) : p(pFile)
    {
        _InterlockedIncrement(&p->nRefs);
    }

    void Reset()
    {
        PkmmFile_1410D9600* pFile = p;
        if (pFile)
        {
            p = nullptr;
            if (_InterlockedExchangeAdd(&pFile->nRefs, -1) == 1)
            {
                pFile->pVtbl->pfnDestroy(pFile, 0);
                if (g_0000000141DE7278)
                    g_0000000141DE7278(pFile, 0);
                else
                    sub_00000001407E3030(pFile, 0);
            }
        }
    }
};

inline PkmmFile_1410D9600* New_1410D9360()
{
    PkmmFile_1410D9600* pFile;
    if (g_0000000141DE7268)
        pFile = (PkmmFile_1410D9600*)g_0000000141DE7268(sizeof(PkmmFile_1410D9600), 8, 0);
    else
        pFile = (PkmmFile_1410D9600*)sub_00000001407E2F70(sizeof(PkmmFile_1410D9600), 8, 0);
    if (pFile)
    {
        pFile->nRefs = 0;
        pFile->unk0x0C = 0;
        pFile->pVtbl = (const PkmmFileVtbl_1410D9360*)g_00000001417BD0B8;
        pFile->nVersion = g_0000000141F64F2C;
        pFile->p18 = nullptr;
        pFile->p20 = nullptr;
        pFile->p28 = nullptr;
        new (&pFile->tBlock30) Block_1410D9360;
        new (&pFile->tBlock48) Block_1410D9360;
        new (&pFile->tBlock60) Block_1410D9360;
        new (&pFile->tBlock78) Block_1410D9360;
    }
    return pFile;
}

// 0x00000001410D9360
Ref_1410D9360 sub_00000001410D9360(void* p1, void* p2, void* p3)
{
    Ref_1410D9360 tRef;
    if (PkmmFile_1410D9600* pFile = New_1410D9360())
    {
        tRef = Ref_1410D9360(pFile);
        if (tRef.p && !tRef.p->pVtbl->pfnInit(tRef.p, p1, p2, p3))
            tRef.Reset();
    }
    return tRef;
}
