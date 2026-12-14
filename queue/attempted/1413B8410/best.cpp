// Constructor: an inline-buffer string, two empty arrays, then the message fields set to the shared empty string.
struct ProtoString_1413B9650;
void sub_0000000140713320();   // 0x0000000140713320
extern void* g_0000000141805308[];   // 0x0000000141805308
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Array_1413B8410
{
    void* pFirst;       // 0x00
    void* pLast;        // 0x08
    int nCount;         // 0x10
};

struct Object_1413B8410
{
    void** pVtbl;                           // 0x00
    char* pText;                            // 0x08
    unsigned long long nLength;             // 0x10
    unsigned long long nCapacity;           // 0x18
    char aInline[0x10];                     // 0x20
    void* p30;                              // 0x30
    ProtoString_1413B9650* pString38;       // 0x38
    ProtoString_1413B9650* pString40;       // 0x40
    ProtoString_1413B9650* pString48;       // 0x48
    void* p50;                              // 0x50
    ProtoString_1413B9650* pString58;       // 0x58
    Array_1413B8410 tFirst;                 // 0x60
    Array_1413B8410 tSecond;                // 0x78
};

// 0x00000001413B8410
Object_1413B8410* sub_00000001413B8410(Object_1413B8410* pThis)
{
    pThis->pVtbl = g_0000000141805308;
    char* pInline = pThis->aInline;
    pThis->nLength = 0;
    pThis->pText = pInline;
    pThis->nCapacity = 0x800000000000000Full;
    pInline[0] = 0;
    pThis->tFirst.pFirst = 0;
    pThis->tFirst.pLast = 0;
    pThis->tFirst.nCount = 0;
    pThis->tSecond.pFirst = 0;
    pThis->tSecond.pLast = 0;
    pThis->tSecond.nCount = 0;
    sub_0000000140713320();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    pThis->p30 = 0;
    pThis->pString38 = pEmpty;
    pThis->pString40 = pEmpty;
    pThis->pString48 = pEmpty;
    pThis->pString58 = pEmpty;
    pThis->p50 = 0;
    return pThis;
}
