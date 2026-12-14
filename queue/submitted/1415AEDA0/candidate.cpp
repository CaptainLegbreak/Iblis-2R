struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_1400DB4E0;
struct List_1400DB630;

// One entry of the 8-entry array; 0xB8 bytes.
struct sub_00000001400D53D0_Object
{
    char unk0x00[0xB8];
};

struct Tables_1400D5330
{
    Tables_1400D5330::~Tables_1400D5330();   // 0x00000001400D5330
};

extern Array_1400DB4E0 g_0000000141F89130;   // 0x0000000141F89130
extern void* g_0000000141F7C800;   // 0x0000000141F7C800
extern long long g_0000000141F7C810;   // 0x0000000141F7C810
// One past the end of an 8-entry array.
extern sub_00000001400D53D0_Object g_0000000141F7C4D8[];   // 0x0000000141F7C4D8
extern List_1400DB630 g_0000000141F7BEE8;   // 0x0000000141F7BEE8
extern Tables_1400D5330 g_0000000141F7B1F0;   // 0x0000000141F7B1F0

void sub_00000001400DB4E0(Array_1400DB4E0* pArray);   // 0x00000001400DB4E0
void sub_00000001400D53D0(sub_00000001400D53D0_Object* pEntry);   // 0x00000001400D53D0
void sub_00000001400DB630(List_1400DB630* pList);   // 0x00000001400DB630

// Destructor of a static object (registered with atexit): tears its members down in reverse order, freeing the
// heap buffer of the one that owns one.
// 0x00000001415AEDA0
void sub_00000001415AEDA0()
{
    sub_00000001400DB4E0(&g_0000000141F89130);
    if (g_0000000141F7C810 >= 0)
    {
        void* pMemory = g_0000000141F7C800;
        sub_0000000140BB4BD0()->Free(pMemory);
        g_0000000141F7C800 = nullptr;
    }

    long long nCount = 8;
    sub_00000001400D53D0_Object* pEntry = g_0000000141F7C4D8;
    do
    {
        --pEntry;
        sub_00000001400D53D0(pEntry);
    }
    while (--nCount);

    sub_00000001400DB630(&g_0000000141F7BEE8);
    g_0000000141F7B1F0.~Tables_1400D5330();
}
