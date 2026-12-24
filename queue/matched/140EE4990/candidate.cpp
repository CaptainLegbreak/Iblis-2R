struct Array_000000014078BEF0
{
    unsigned int nHeader;   // count, top bit set when the elements are on the heap
    void* pHeap;   // 0x08

    void* Data()
    {
        return (int)nHeader < 0 ? pHeap : (void*)(((unsigned long long)this + 0xF) & ~7ull);
    }
};

struct Slot_14077D500;
void sub_000000014077D500(Slot_14077D500* pData, int nFirst, int nCount);   // 0x000000014077D500
void sub_000000014077BB60(Array_000000014078BEF0* pArray);   // 0x000000014077BB60
// iblis: differs the same small-buffer array, seen through the header view that 0x14078BEF0 also uses

struct Element_14077D590
{
    Array_000000014078BEF0 tArray;  // 0x00
    char unk0x10[0x40];
};

inline void DestroyArray_140EE4990(Array_000000014078BEF0* pThis)
{
    if (pThis->Data())
    {
        unsigned int nCount = pThis->nHeader & 0x7FFFFFFF;
        sub_000000014077D500((Slot_14077D500*)pThis->Data(), 0, nCount);
    }
    sub_000000014077BB60(pThis);
}


extern const char g_00000001416C3690[];   // 0x00000001416C3690
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0

void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0

struct RefArray_140778900;
void sub_0000000140778900(RefArray_140778900* pObject);   // 0x0000000140778900

struct Object_140EE4990
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x18 - 0x08];
    char aMember[0x50 - 0x18];              // 0x18
    Array_000000014078BEF0 tFirst;          // 0x50
    char unk0x60[0xA0 - 0x60];
    Array_000000014078BEF0 tSecond;         // 0xA0
    char unk0xB0[0x100 - 0xB0];
    char aMember100[0x10];                  // 0x100
    char aMember110[0x10];                  // 0x110
};

// Destructor: destroys the members at 0x110 and 0x100 and both small-buffer arrays, then falls back to the base, which destroys the member at 0x18.
// 0x0000000140EE4990
void sub_0000000140EE4990(Object_140EE4990* pThis)
{
    pThis->pVtbl = g_00000001416C3690;
    sub_0000000140778900((RefArray_140778900*)pThis->aMember110);
    sub_0000000140778900((RefArray_140778900*)pThis->aMember100);
    DestroyArray_140EE4990(&pThis->tSecond);
    DestroyArray_140EE4990(&pThis->tFirst);
    pThis->pVtbl = g_0000000141668FC0;
    sub_000000014077BBD0(pThis->aMember);
}
