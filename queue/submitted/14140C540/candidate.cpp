extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct List_1407245B0;
void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct Item_14140C540
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
};

struct Message_14140C540
{
    void* pVtbl;                            // 0x00
    char* pUnknownData;                     // 0x08
    unsigned long long nUnknownSize;        // 0x10
    char pad18[0x30 - 0x18];                // 0x18
    unsigned int nHasBits;                  // 0x30
    char pad34[0x4];                        // 0x34
    unsigned long long n38;                 // 0x38
    Item_14140C540** ppItems;               // 0x40
    int nItems;                             // 0x48
    char pad4C[0x58 - 0x4C];                // 0x4C
    char tList[0x70 - 0x58];                // 0x58
    unsigned long long n70;                 // 0x70
};

// Clears the message: the two scalars when set, each repeated item, the list, the has-bits and the unknown-field bytes.
// 0x000000014140C540
void sub_000000014140C540(Message_14140C540* pThis)
{
    if (pThis->nHasBits & 0x19)
    {
        memset(&pThis->n70, 0, sizeof(pThis->n70));
        memset(&pThis->n38, 0, sizeof(pThis->n38));
    }
    for (int i = 0; i < pThis->nItems; ++i)
        pThis->ppItems[i]->Clear();
    pThis->nItems = 0;
    sub_00000001407245B0((List_1407245B0*)pThis->tList);
    memset(&pThis->nHasBits, 0, sizeof(pThis->nHasBits));
    *pThis->pUnknownData = 0;
    pThis->nUnknownSize = 0;
}
