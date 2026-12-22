extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)

struct Manager_C84210;
Manager_C84210* sub_0000000140C84210();   // 0x0000000140C84210
struct Slot_14068FF20 { char unknown[0x30]; int state; char tail[4]; };
struct Owner_14068FF20;
Slot_14068FF20* sub_000000014068FF20(Owner_14068FF20* self);   // 0x000000014068FF20
void sub_0000000140C95A90(unsigned long long nIndex);   // 0x0000000140C95A90
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs the tree's name comes from one unit's member operator= (0x140C46120); 256 units call it as this plain string assign

struct ProtoString_1413B9650
{
    char* pData;
    unsigned long long nSize;

    void clear() { *pData = 0; nSize = 0; }
};

// A repeated string field (RepeatedPtrField<string>).
struct RepeatedPtrField_140690780
{
    ProtoString_1413B9650** ppElements;   // 0x00
    int nSize;                 // 0x08
    int nAllocated;            // 0x0C
    int nCapacity;             // 0x10

    void Clear()
    {
        for (int i = 0; i < nSize; ++i)
            ppElements[i]->clear();
        nSize = 0;
    }
};
ProtoString_1413B9650* sub_0000000140690780(RepeatedPtrField_140690780* pField);   // 0x0000000140690780

struct Array_140A692E0
{
    void Reserve(int nMinimum);   // 0x0000000140A692E0
};

struct Message_14068BB60
{
    char aPad[0x30];
    RepeatedPtrField_140690780 tNames;      // 0x30
};
struct Owner_14068BB60;
Message_14068BB60* sub_000000014068BB60(Owner_14068BB60* pThis);   // 0x000000014068BB60

struct Child_14068C7E0
{
    void* pVtbl;
    const char* szName;                     // 0x08
    char aPad10[0x41];
    bool bVisible;                          // 0x51
};

struct UI_14068C7E0
{
    char aPad[0x58];
    Child_14068C7E0** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
};

inline bool SameName_14068C7E0(const char* a, const char* b)
{
    int ca = (unsigned char)*a;
    int cb = (unsigned char)*b;
    for (unsigned long long i = 1; ca; ++i)
    {
        if (ca != cb)
            return false;
        ca = (unsigned char)a[i];
        cb = (unsigned char)b[i];
    }
    return ca == cb;
}

// Reports the names of the visible top-level panels (apart from the focus manager and the global data).
// 0x000000014068C7E0
void sub_000000014068C7E0(UI_14068C7E0* self)
{
    Slot_14068FF20* pSlot = sub_000000014068FF20((Owner_14068FF20*)((char*)sub_0000000140C84210() + 0x70));
    RepeatedPtrField_140690780* pNames = &sub_000000014068BB60((Owner_14068BB60*)pSlot)->tNames;
    pNames->Clear();
    ((Array_140A692E0*)pNames)->Reserve((int)self->nChildren);
    for (Child_14068C7E0** pp = self->ppChildren, **ppEnd = self->ppChildren + self->nChildren; pp != ppEnd; ++pp)
    {
        Child_14068C7E0* pChild = *pp;
        const char* szName = pChild->szName;
        if (SameName_14068C7E0(szName, "FocusManager") || SameName_14068C7E0(szName, "GlobalData") || !pChild->bVisible)
            continue;
        sub_0000000140069E00(sub_0000000140690780(pNames), szName, *szName ? strlen(szName) : 0);
    }
    pSlot->state = 2;
    sub_0000000140C95A90(0);
}
