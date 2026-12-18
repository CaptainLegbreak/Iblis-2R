// UnitInspector.cpp: destructor of an inspector record: three vectors of owned-buffer entries (+0xE0, +0x200,
// +0x320, destroyed by 0x1401654E0) and three blz vectors (+0x20, +0x48, +0x70), destroyed in reverse order.

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);
};
struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};
DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct sub_0000000140165570_Vector
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~sub_0000000140165570_Vector()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pMemory);
        }
    }
};

struct sub_00000001401654E0_Entry;

struct sub_00000001401654E0_Vector
{
    sub_00000001401654E0_Entry* pData;                 // +0x00
    unsigned long long nSize;                          // +0x08
    long long nCapacity;                               // +0x10

    ~sub_00000001401654E0_Vector();   // 0x00000001401654E0
};

struct sub_0000000140165570_Record
{
    char _unk0x000[0x20];
    sub_0000000140165570_Vector tVector20;             // +0x020
    char _unk0x038[0x10];
    sub_0000000140165570_Vector tVector48;             // +0x048
    char _unk0x060[0x10];
    sub_0000000140165570_Vector tVector70;             // +0x070
    char _unk0x088[0x58];
    sub_00000001401654E0_Vector tEntriesE0;            // +0x0E0
    char _unk0x0F8[0x108];
    sub_00000001401654E0_Vector tEntries200;           // +0x200
    char _unk0x218[0x108];
    sub_00000001401654E0_Vector tEntries320;           // +0x320

    ~sub_0000000140165570_Record();
};

// 0x0000000140165570
sub_0000000140165570_Record::~sub_0000000140165570_Record()
{
}
