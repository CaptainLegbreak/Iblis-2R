typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

static inline void FreeBlock_14107B2D0(void* p)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, 0);
    else
        sub_00000001407E3030(p, 0);
}

struct Table_141054FA0;
void sub_0000000141054FA0(Table_141054FA0* pTable);   // 0x0000000141054FA0

// A 0x58-byte element whose first word is a heap block.
struct Element_14107B2D0
{
    void* pData;                            // 0x00
    char unk0x08[0x50];

    ~Element_14107B2D0()
    {
        if (pData)
        {
            FreeBlock_14107B2D0(pData);
            pData = nullptr;
        }
    }
};

struct Handle_14107B2D0 { unsigned int nA, nB; Handle_14107B2D0() : nA(0), nB(0) {} };
#pragma pack(push, 4)
struct Object_14107B2D0
{
    Handle_14107B2D0 tHandle;               // 0x00
    char tTable[0x58];                      // 0x08, cleared by sub_0000000141054FA0
    Element_14107B2D0* pElements;           // 0x60
    unsigned int nCount;                    // 0x68
    unsigned long long nCapacity;           // 0x6C (unaligned, packed after the count)
};
#pragma pack(pop)

// Clears the object: the table at 0x08, every element of the array at 0x60 and the array itself, then the
// leading handle.
// 0x000000014107B2D0
void sub_000000014107B2D0(Object_14107B2D0* pThis)
{
    sub_0000000141054FA0((Table_141054FA0*)pThis->tTable);
    {
        unsigned int n = pThis->nCount;
        Element_14107B2D0* pEnd = pThis->pElements + n;
        for (int i = -(int)n; i < 0; ++i)
            pEnd[i].~Element_14107B2D0();
    }
    pThis->nCount = 0;
    if (pThis->pElements)
    {
        FreeBlock_14107B2D0(pThis->pElements);
        pThis->pElements = nullptr;
    }
    pThis->nCapacity = 0;
    pThis->tHandle = Handle_14107B2D0();
}
