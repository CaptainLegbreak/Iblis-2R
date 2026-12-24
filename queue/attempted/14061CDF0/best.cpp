extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)

struct Manager_C84210;
Manager_C84210* sub_0000000140C088E0();   // 0x0000000140C088E0
struct Slot_140620400 { char unknown[0x30]; int state; char tail[4]; };
struct Owner_140620400;
Slot_140620400* sub_0000000140620400(Owner_140620400* self);   // 0x0000000140620400
void sub_0000000140C1A160(unsigned long long nIndex);   // 0x0000000140C1A160
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs the tree's name comes from one unit's member operator= (0x140BCACF0); 256 units call it as this plain string assign

struct ProtoString_14132B2C0
{
    char* pData;
    unsigned long long nSize;

    void clear() { *pData = 0; nSize = 0; }
};

// A repeated string field (RepeatedPtrField<string>).
struct RepeatedPtrField_140620C60
{
    ProtoString_14132B2C0** ppElements;   // 0x00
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
ProtoString_14132B2C0* sub_0000000140620C60(RepeatedPtrField_140620C60* pField);   // 0x0000000140620C60

struct Array_1409EF5D0
{
    void Reserve(int nMinimum);   // 0x00000001409EF5D0
};

struct Message_14061C170
{
    char aPad[0x30];
    RepeatedPtrField_140620C60 tNames;      // 0x30
};
struct Owner_14061C170;
Message_14061C170* sub_000000014061C170(Owner_14061C170* pThis);   // 0x000000014061C170

struct Child_14061CDF0
{
    void* pVtbl;
    const char* szName;                     // 0x08
    char aPad10[0x41];
    bool bVisible;                          // 0x51
};

struct UI_14061CDF0
{
    char aPad[0x58];
    Child_14061CDF0** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
};

inline bool SameName_14061CDF0(const char* a, const char* b)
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
// 0x000000014061CDF0
void sub_000000014061CDF0(UI_14061CDF0* self)
{
    Slot_140620400* pSlot = sub_0000000140620400((Owner_140620400*)((char*)sub_0000000140C088E0() + 0x70));
    RepeatedPtrField_140620C60* pNames = &sub_000000014061C170((Owner_14061C170*)pSlot)->tNames;
    pNames->Clear();
    ((Array_1409EF5D0*)pNames)->Reserve((int)self->nChildren);
    for (Child_14061CDF0** pp = self->ppChildren, **ppEnd = self->ppChildren + self->nChildren; pp != ppEnd; ++pp)
    {
        Child_14061CDF0* pChild = *pp;
        const char* szName = pChild->szName;
        if (SameName_14061CDF0(szName, "FocusManager") || SameName_14061CDF0(szName, "GlobalData") || !pChild->bVisible)
            continue;
        sub_00000001400648B0(sub_0000000140620C60(pNames), szName, *szName ? strlen(szName) : 0);
    }
    pSlot->state = 2;
    sub_0000000140C1A160(0);
}
