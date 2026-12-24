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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern const char g_00000001416DDE98[];   // 0x00000001416DDE98
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct Message_1410F8230
{
    void SharedDtor();   // 0x00000001410F8230
};
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pArray);   // 0x00000001406B4820
void sub_0000000140A02FE0(void* p0);   // 0x0000000140A02FE0

struct D2Object1410F3030Strc;
void sub_00000001410F3030(D2Object1410F3030Strc* pObject);   // 0x00000001410F3030
struct Array_140B8F8A0;
void sub_0000000140B8F8A0(Array_140B8F8A0* pArray);   // 0x0000000140B8F8A0
struct Array_140B8F940;
void sub_0000000140B8F940(Array_140B8F940* pArray);   // 0x0000000140B8F940
struct Element_14063F490;
void sub_000000014063F490(Element_14063F490* pFirst, Element_14063F490* pLast);   // 0x000000014063F490

struct Entry_140B8BB00
{
    char aData[0x208];
};

struct Owner_140B8BB00
{
    char pad0000[0x08];
    Entry_140B8BB00* pEntries;                  // 0x0008
    unsigned long long nEntries;                // 0x0010
    unsigned long long nCapacity : 63;          // 0x0018
    unsigned long long bNotOwned : 1;
    char pad0020[0x20];
    char aMember40[0x340];                      // 0x0040
    char aMember380[0x2500];                    // 0x0380
    char aMember2B00[0x28];                     // 0x2B00
    char aMember2B28[0x30];                     // 0x2B28
};

// 0x0000000140B8BB00
void sub_0000000140B8BB00(Owner_140B8BB00* pThis)
{
    char* pMember = pThis->aMember2B28;
    *reinterpret_cast<const void**>(pMember) = g_00000001416DDE98;
    reinterpret_cast<Message_1410F8230*>(pMember)->SharedDtor();
    sub_00000001406B4820(reinterpret_cast<Array_1406B4820*>(pMember + 0x18));
    sub_0000000140A02FE0(pMember + 0x8);
    *reinterpret_cast<const void**>(pMember) = g_000000014167F0C8;
    sub_00000001410F3030(reinterpret_cast<D2Object1410F3030Strc*>(pThis->aMember2B00));
    sub_0000000140B8F8A0(reinterpret_cast<Array_140B8F8A0*>(pThis->aMember380));
    sub_0000000140B8F940(reinterpret_cast<Array_140B8F940*>(pThis->aMember40));
    sub_000000014063F490(reinterpret_cast<Element_14063F490*>(pThis->pEntries),
                         reinterpret_cast<Element_14063F490*>(pThis->pEntries + pThis->nEntries));
    if (!pThis->bNotOwned)
    {
        Entry_140B8BB00* pOld = pThis->pEntries;
        sub_0000000140B3AC60()->Free(pOld);
        pThis->pEntries = nullptr;
    }
}
