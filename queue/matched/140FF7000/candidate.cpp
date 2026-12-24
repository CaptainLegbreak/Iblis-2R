typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

static inline void FreeBlock_140FF7000(void* p)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        sub_0000000140771F10(p, 0);
}

struct Table_140FD0CD0;
void sub_0000000140FD0CD0(Table_140FD0CD0* pTable);   // 0x0000000140FD0CD0

// A 0x58-byte element whose first word is a heap block.
struct Element_140FF7000
{
    void* pData;                            // 0x00
    char unk0x08[0x50];

    ~Element_140FF7000()
    {
        if (pData)
        {
            FreeBlock_140FF7000(pData);
            pData = nullptr;
        }
    }
};

struct Handle_140FF7000 { unsigned int nA, nB; Handle_140FF7000() : nA(0), nB(0) {} };
#pragma pack(push, 4)
struct Object_140FF7000
{
    Handle_140FF7000 tHandle;               // 0x00
    char tTable[0x58];                      // 0x08, cleared by sub_0000000140FD0CD0
    Element_140FF7000* pElements;           // 0x60
    unsigned int nCount;                    // 0x68
    unsigned long long nCapacity;           // 0x6C (unaligned, packed after the count)
};
#pragma pack(pop)

// Clears the object: the table at 0x08, every element of the array at 0x60 and the array itself, then the
// leading handle.
// 0x0000000140FF7000
void sub_0000000140FF7000(Object_140FF7000* pThis)
{
    sub_0000000140FD0CD0((Table_140FD0CD0*)pThis->tTable);
    {
        unsigned int n = pThis->nCount;
        Element_140FF7000* pEnd = pThis->pElements + n;
        for (int i = -(int)n; i < 0; ++i)
            pEnd[i].~Element_140FF7000();
    }
    pThis->nCount = 0;
    if (pThis->pElements)
    {
        FreeBlock_140FF7000(pThis->pElements);
        pThis->pElements = nullptr;
    }
    pThis->nCapacity = 0;
    pThis->tHandle = Handle_140FF7000();
}
