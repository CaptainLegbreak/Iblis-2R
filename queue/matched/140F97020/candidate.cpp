typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both
struct Counted_1407E6130;
void sub_00000001407E6130(Counted_1407E6130** ppItems, int nFirst, int nEnd);   // 0x00000001407E6130
void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0
struct Array_140F97870;
void sub_0000000140F97870(Array_140F97870* pArray);   // 0x0000000140F97870
struct Array_140F977D0;
void sub_0000000140F977D0(Array_140F977D0* pArray);   // 0x0000000140F977D0
extern const char g_00000001417560E8[];   // 0x00000001417560E8

inline void Free_140F97020(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct RefArray_140F97020
{
    Counted_1407E6130** ppItems;
    int nCount;
    ~RefArray_140F97020()
    {
        if (ppItems)
        {
            sub_00000001407E6130(ppItems, 0, nCount);
            if (ppItems)
            {
                Free_140F97020(ppItems);
                ppItems = 0;
            }
        }
    }
};

struct Object_140F97020
{
    const void* pVtbl;                      // 0x00
    char pad08[0x18 - 0x08];
    char t18[0x58 - 0x18];                  // 0x18
    RefArray_140F97020 t58;                 // 0x58
    RefArray_140F97020 t68;                 // 0x68
    char pad78[8];
    char t80[0x10];                         // 0x80
    char t90[0x10];                         // 0x90
    void* pA0;                              // 0xA0
};

// 0x0000000140F97020
void sub_0000000140F97020(Object_140F97020* pThis)
{
    if (pThis->pA0)
    {
        Free_140F97020(pThis->pA0);
        pThis->pA0 = 0;
    }
    sub_0000000140F97870((Array_140F97870*)pThis->t90);
    sub_0000000140F977D0((Array_140F977D0*)pThis->t80);
    pThis->t68.~RefArray_140F97020();
    pThis->t58.~RefArray_140F97020();
    pThis->pVtbl = g_00000001417560E8;
    sub_00000001407ECCF0(pThis->t18);
}
