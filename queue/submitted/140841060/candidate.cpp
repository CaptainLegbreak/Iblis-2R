struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_000000014090D6F0(void* pItem);   // 0x000000014090D6F0
// iblis: differs the item is passed in rcx
struct PointerArray_14057E370;
void sub_000000014057E370(PointerArray_14057E370* pArray);   // 0x000000014057E370
struct PointerArray_1405A3410;
void sub_00000001405A3410(PointerArray_1405A3410* pArray);   // 0x00000001405A3410

struct Owner_140843F40;
struct Array_140843F40
{
    Owner_140843F40* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_140843F40();                     // 0x0000000140843F40
};
struct Owner_14082D7F0;
struct Array_14082D7F0
{
    Owner_14082D7F0* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_14082D7F0();                     // 0x000000014082D7F0
};
struct Owner_140843ED0;
struct Array_140843ED0
{
    Owner_140843ED0* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_140843ED0();                     // 0x0000000140843ED0
};
struct Owner_140843E60;
struct Array_140843E60
{
    Owner_140843E60* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_140843E60();                     // 0x0000000140843E60
};
struct Owner_140843FB0;
struct Array_140843FB0
{
    Owner_140843FB0* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_140843FB0();                     // 0x0000000140843FB0
};
struct Owner_140843DF0;
struct Array_140843DF0
{
    Owner_140843DF0* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_140843DF0();                     // 0x0000000140843DF0
};

struct Owner_140841060
{
    void* pOwned;

    ~Owner_140841060()
    {
        if (pOwned)
            sub_000000014090D6F0(pOwned);
    }
};
struct Array_140841060
{
    Owner_140841060* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_140841060()
    {
        Owner_140841060* pEnd = pData + nCount;
        for (Owner_140841060* pElement = pData; pElement != pEnd; ++pElement)
            pElement->~Owner_140841060();
        if (!bNotOwned)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
            pData = nullptr;
        }
    }
};
struct ArrayA_140841060
{
    void* aData[3];
    ~ArrayA_140841060() { sub_00000001405A3410((PointerArray_1405A3410*)this); }
};
struct ArrayB_140841060
{
    void* aData[3];
    ~ArrayB_140841060() { sub_000000014057E370((PointerArray_14057E370*)this); }
};

// Growable arrays of owned pointers, most followed by their own inline storage.
struct Object_140841060
{
    Array_140841060 tArray0;                // 0x0
    char aStorage0[0x800];
    Array_140843F40 tArray818;              // 0x818
    char aStorage1[0x8];
    Array_14082D7F0 tArray838;              // 0x838
    char aStorage2[0x100];
    Array_140843ED0 tArray950;              // 0x950
    char aStorage3[0x100];
    Array_140843E60 tArrayA68;              // 0xA68
    char aStorage4[0x8];
    Array_140843FB0 tArrayA88;              // 0xA88
    char aStorage5[0x100];
    Array_140843DF0 tArrayBA0;              // 0xBA0
    char aStorage6[0x200];
    ArrayA_140841060 tArrayDB8;             // 0xDB8
    char aStorage7[0x8];
    ArrayB_140841060 tArrayDD8;             // 0xDD8

    ~Object_140841060();
};

// Releases the arrays, last to first.
// 0x0000000140841060
Object_140841060::~Object_140841060()
{
}
