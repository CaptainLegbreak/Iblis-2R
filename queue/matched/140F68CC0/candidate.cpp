struct Array_00000001407FD010
{
    unsigned int nHeader;   // count, top bit set when the elements are on the heap
    void* pHeap;   // 0x08

    void* Data()
    {
        return (int)nHeader < 0 ? pHeap : (void*)(((unsigned long long)this + 0xF) & ~7ull);
    }
};

struct Slot_1407EE620;
void sub_00000001407EE620(Slot_1407EE620* pData, int nFirst, int nCount);   // 0x00000001407EE620
void sub_00000001407ECC80(Array_00000001407FD010* pArray);   // 0x00000001407ECC80
// iblis: differs the same small-buffer array, seen through the header view that 0x1407FD010 also uses

struct Element_1407EE6B0
{
    Array_00000001407FD010 tArray;  // 0x00
    char unk0x10[0x40];
};

inline void DestroyArray_140F68CC0(Array_00000001407FD010* pThis)
{
    if (pThis->Data())
    {
        unsigned int nCount = pThis->nHeader & 0x7FFFFFFF;
        sub_00000001407EE620((Slot_1407EE620*)pThis->Data(), 0, nCount);
    }
    sub_00000001407ECC80(pThis);
}


extern const char g_00000001417B0C90[];   // 0x00000001417B0C90
extern const char g_00000001417560E8[];   // 0x00000001417560E8

void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0

struct RefArray_1407E9A20;
void sub_00000001407E9A20(RefArray_1407E9A20* pObject);   // 0x00000001407E9A20

struct Object_140F68CC0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x18 - 0x08];
    char aMember[0x50 - 0x18];              // 0x18
    Array_00000001407FD010 tFirst;          // 0x50
    char unk0x60[0xA0 - 0x60];
    Array_00000001407FD010 tSecond;         // 0xA0
    char unk0xB0[0x100 - 0xB0];
    char aMember100[0x10];                  // 0x100
    char aMember110[0x10];                  // 0x110
};

// Destructor: destroys the members at 0x110 and 0x100 and both small-buffer arrays, then falls back to the base, which destroys the member at 0x18.
// 0x0000000140F68CC0
void sub_0000000140F68CC0(Object_140F68CC0* pThis)
{
    pThis->pVtbl = g_00000001417B0C90;
    sub_00000001407E9A20((RefArray_1407E9A20*)pThis->aMember110);
    sub_00000001407E9A20((RefArray_1407E9A20*)pThis->aMember100);
    DestroyArray_140F68CC0(&pThis->tSecond);
    DestroyArray_140F68CC0(&pThis->tFirst);
    pThis->pVtbl = g_00000001417560E8;
    sub_00000001407ECCF0(pThis->aMember);
}
