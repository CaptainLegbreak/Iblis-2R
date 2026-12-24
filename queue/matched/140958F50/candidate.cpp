namespace
{
// Empties every list in the object and in each of its child records (sizes only, storage kept); always succeeds.
struct List_140958EC0
{
    void* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct Child_140958EC0
{
    char unk0x00[0x10];
    unsigned long long nCount;              // 0x10
    List_140958EC0 aLists[4];               // 0x18
};

struct Object_140958EC0
{
    char unk0x00[0xB0];
    List_140958EC0 tListB0;                 // 0xB0
    unsigned long long nC8;                 // 0xC8
    char unk0xD0[8];
    List_140958EC0 aLists[7];               // 0xD8
    char unk0x180[0x28];
    Child_140958EC0** ppChildren;           // 0x1A8
    unsigned long long nChildren;           // 0x1B0
};

// 0x0000000140958EC0
__declspec(noinline) bool sub_0000000140958EC0_impl(Object_140958EC0* pObject)
{
    for (int i = 0; i < 7; ++i)
        pObject->aLists[i].nSize = 0;
    Child_140958EC0** ppEnd = pObject->ppChildren + pObject->nChildren;
    for (Child_140958EC0** ppChild = pObject->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        (*ppChild)->nCount = 0;
        for (int i = 0; i < 4; ++i)
            (*ppChild)->aLists[i].nSize = 0;
    }
    pObject->tListB0.nSize = 0;
    pObject->nC8 = 0;
    return true;
}
}

inline bool sub_0000000140958EC0(Object_140958EC0* pObject) { return sub_0000000140958EC0_impl(pObject); }

#pragma pack(push, 4)
struct Range_140958F50
{
    char a00[0x14];
    unsigned long long nUsed;   // 0x14
};
#pragma pack(pop)

struct Slot_140958F50
{
    void* pKey;             // 0x00
    Range_140958F50* pRange;    // 0x08
};

struct SlotArray_140958F50
{
    Slot_140958F50* pData;
    unsigned long long nSize;

    Slot_140958F50* begin() { return pData; }
    Slot_140958F50* end() { return pData + nSize; }
};

struct Child_140958F50
{
    char a00[8];
    unsigned long long n08;     // 0x08
    char a10[8];
    unsigned long long n18;     // 0x18
    char a20[0x10];
    unsigned long long n30;     // 0x30
    char a38[0x10];
    unsigned long long n48;     // 0x48
    char a50[0x10];
    unsigned long long n60;     // 0x60
};

#pragma pack(push, 4)
struct Object_140958F50
{
    char a000[0x80];
    SlotArray_140958F50 tSlots; // 0x80
    char a090[0x20];
    unsigned long long nB0;     // 0xB0
    char a0B8[8];
    unsigned long long nC0;     // 0xC0
    char a0C8[0x10];
    unsigned long long nD8;     // 0xD8
    char a0E0[0x10];
    unsigned long long nF0;     // 0xF0
    char a0F8[0x10];
    unsigned long long n108;    // 0x108
    char a110[0x10];
    unsigned long long n120;    // 0x120
    char a128[0x10];
    unsigned long long n138;    // 0x138
    char a140[0x10];
    unsigned long long n150;    // 0x150
    char a158[0x10];
    unsigned long long n168;    // 0x168
    void* p170;                 // 0x170
    char a178[0x1C];
    unsigned long long n194;    // 0x194 (unaligned)
    char a19C[0xC];
    Child_140958F50** ppChildren;   // 0x1A8
    unsigned long long nChildren;   // 0x1B0
};
#pragma pack(pop)

// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param0_140958F50 { Object_140958F50* value; };
// Resets the object for reuse: clears its counters, empties every slot's range, clears the pending lists when there
// are any, and clears each child's counters. Storage is kept.
// 0x0000000140958F50
void sub_0000000140958F50(Param0_140958F50 pObject_p)
{
    Object_140958F50* pObject = pObject_p.value;
    pObject->nB0 = 0;
    pObject->nC0 = 0;
    pObject->nD8 = 0;
    pObject->nF0 = 0;
    pObject->n108 = 0;
    pObject->n120 = 0;
    pObject->n138 = 0;
    pObject->n150 = 0;
    pObject->n194 = 0;
    for (Slot_140958F50& tSlot : pObject->tSlots)
        tSlot.pRange->nUsed = 0;
    pObject->n168 = 0;
    if (pObject->p170)
        sub_0000000140958EC0(reinterpret_cast<Object_140958EC0*>(pObject));
    Child_140958F50** ppEnd = pObject->ppChildren + pObject->nChildren;
    for (Child_140958F50** ppChild = pObject->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        (*ppChild)->n08 = 0;
        (*ppChild)->n18 = 0;
        (*ppChild)->n30 = 0;
        (*ppChild)->n48 = 0;
        (*ppChild)->n60 = 0;
    }
}
