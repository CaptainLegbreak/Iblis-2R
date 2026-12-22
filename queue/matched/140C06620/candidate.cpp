// Destructor body of a large owner: tears down the callable member at 0x2B28 (its own cleanup, its two members,
// then its base vtable), the members at 0x2B00, 0x380 and 0x40, and the array of 0x228-byte entries at 0x8.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern const char g_00000001417CB438[];   // 0x00000001417CB438
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct Message_14117C750
{
    void SharedDtor();   // 0x000000014117C750
};
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pArray);   // 0x0000000140724520
void sub_0000000140A7CCF0(void* p0);   // 0x0000000140A7CCF0

struct D2Object1411774E0Strc;
void sub_00000001411774E0(D2Object1411774E0Strc* pObject);   // 0x00000001411774E0
struct Array_140C0A570;
void sub_0000000140C0A570(Array_140C0A570* pArray);   // 0x0000000140C0A570
struct Array_140C0A610;
void sub_0000000140C0A610(Array_140C0A610* pArray);   // 0x0000000140C0A610
struct Element_1406AEC90;
void sub_00000001406AEC90(Element_1406AEC90* pFirst, Element_1406AEC90* pLast);   // 0x00000001406AEC90

struct Entry_140C06620
{
    char aData[0x228];
};

struct Owner_140C06620
{
    char pad0000[0x08];
    Entry_140C06620* pEntries;                  // 0x0008
    unsigned long long nEntries;                // 0x0010
    unsigned long long nCapacity : 63;          // 0x0018
    unsigned long long bNotOwned : 1;
    char pad0020[0x20];
    char aMember40[0x340];                      // 0x0040
    char aMember380[0x2780];                    // 0x0380
    char aMember2B00[0x28];                     // 0x2B00
    char aMember2B28[0x30];                     // 0x2B28
};

// 0x0000000140C06620
void sub_0000000140C06620(Owner_140C06620* pThis)
{
    char* pMember = pThis->aMember2B28;
    *reinterpret_cast<const void**>(pMember) = g_00000001417CB438;
    reinterpret_cast<Message_14117C750*>(pMember)->SharedDtor();
    sub_0000000140724520(reinterpret_cast<Array_140724520*>(pMember + 0x18));
    sub_0000000140A7CCF0(pMember + 0x8);
    *reinterpret_cast<const void**>(pMember) = g_000000014176C5F0;
    sub_00000001411774E0(reinterpret_cast<D2Object1411774E0Strc*>(pThis->aMember2B00));
    sub_0000000140C0A570(reinterpret_cast<Array_140C0A570*>(pThis->aMember380));
    sub_0000000140C0A610(reinterpret_cast<Array_140C0A610*>(pThis->aMember40));
    sub_00000001406AEC90(reinterpret_cast<Element_1406AEC90*>(pThis->pEntries),
                         reinterpret_cast<Element_1406AEC90*>(pThis->pEntries + pThis->nEntries));
    if (!pThis->bNotOwned)
    {
        Entry_140C06620* pOld = pThis->pEntries;
        sub_0000000140BB4BD0()->Free(pOld);
        pThis->pEntries = nullptr;
    }
}
