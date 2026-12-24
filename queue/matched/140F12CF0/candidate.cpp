typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both
struct Counted_140775010;
void sub_0000000140775010(Counted_140775010** ppItems, int nFirst, int nEnd);   // 0x0000000140775010
void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0
struct Array_140F13540;
void sub_0000000140F13540(Array_140F13540* pArray);   // 0x0000000140F13540
struct Array_140F134A0;
void sub_0000000140F134A0(Array_140F134A0* pArray);   // 0x0000000140F134A0
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0

inline void Free_140F12CF0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct RefArray_140F12CF0
{
    Counted_140775010** ppItems;
    int nCount;
    ~RefArray_140F12CF0()
    {
        if (ppItems)
        {
            sub_0000000140775010(ppItems, 0, nCount);
            if (ppItems)
            {
                Free_140F12CF0(ppItems);
                ppItems = 0;
            }
        }
    }
};

struct Object_140F12CF0
{
    const void* pVtbl;                      // 0x00
    char pad08[0x18 - 0x08];
    char t18[0x58 - 0x18];                  // 0x18
    RefArray_140F12CF0 t58;                 // 0x58
    RefArray_140F12CF0 t68;                 // 0x68
    char pad78[8];
    char t80[0x10];                         // 0x80
    char t90[0x10];                         // 0x90
    void* pA0;                              // 0xA0
};

// 0x0000000140F12CF0
void sub_0000000140F12CF0(Object_140F12CF0* pThis)
{
    if (pThis->pA0)
    {
        Free_140F12CF0(pThis->pA0);
        pThis->pA0 = 0;
    }
    sub_0000000140F13540((Array_140F13540*)pThis->t90);
    sub_0000000140F134A0((Array_140F134A0*)pThis->t80);
    pThis->t68.~RefArray_140F12CF0();
    pThis->t58.~RefArray_140F12CF0();
    pThis->pVtbl = g_0000000141668FC0;
    sub_000000014077BBD0(pThis->t18);
}
