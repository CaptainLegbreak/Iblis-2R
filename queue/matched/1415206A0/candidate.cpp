struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_1400C3D00;
struct List_1400C3E50;

// One entry of the 8-entry array; 0xB8 bytes.
struct sub_00000001400BDC40_Object
{
    char unk0x00[0xB8];
};

struct Tables_1400BDBA0
{
    Tables_1400BDBA0::~Tables_1400BDBA0();   // 0x00000001400BDBA0
};

extern Array_1400C3D00 g_0000000141E99D20;   // 0x0000000141E99D20
extern void* g_0000000141E8D3F0;   // 0x0000000141E8D3F0
extern long long g_0000000141E8D400;   // 0x0000000141E8D400
// One past the end of an 8-entry array.
extern sub_00000001400BDC40_Object g_0000000141E8D0C8[];   // 0x0000000141E8D0C8
extern List_1400C3E50 g_0000000141E8CAD8;   // 0x0000000141E8CAD8
extern Tables_1400BDBA0 g_0000000141E8BDE0;   // 0x0000000141E8BDE0

void sub_00000001400C3D00(Array_1400C3D00* pArray);   // 0x00000001400C3D00
void sub_00000001400BDC40(sub_00000001400BDC40_Object* pEntry);   // 0x00000001400BDC40
void sub_00000001400C3E50(List_1400C3E50* pList);   // 0x00000001400C3E50

// Destructor of a static object (registered with atexit): tears its members down in reverse order, freeing the
// heap buffer of the one that owns one.
// 0x00000001415206A0
void sub_00000001415206A0()
{
    sub_00000001400C3D00(&g_0000000141E99D20);
    if (g_0000000141E8D400 >= 0)
    {
        void* pMemory = g_0000000141E8D3F0;
        sub_0000000140B3AC60()->Free(pMemory);
        g_0000000141E8D3F0 = nullptr;
    }

    long long nCount = 8;
    sub_00000001400BDC40_Object* pEntry = g_0000000141E8D0C8;
    do
    {
        --pEntry;
        sub_00000001400BDC40(pEntry);
    }
    while (--nCount);

    sub_00000001400C3E50(&g_0000000141E8CAD8);
    g_0000000141E8BDE0.~Tables_1400BDBA0();
}
