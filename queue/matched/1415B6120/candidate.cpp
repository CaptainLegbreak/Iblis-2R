struct Element_1405B7050;
// 0x00000001415B6120  lane 2r-djd1
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1415B6120 { unsigned char aData[0x18]; };

void sub_00000001405B7050(Element_1405B7050* pFirst, Element_1405B7050* pLast);   // 0x00000001405B7050
extern Element_1415B6120* g_0000000141A85EF0;   // 0x0000000141A85EF0
extern unsigned long long g_0000000141A85EF8;   // 0x0000000141A85EF8
extern unsigned long long g_0000000141A85F00;   // 0x0000000141A85F00

// 0x00000001415B6120
void sub_00000001415B6120()
{
    sub_00000001405B7050(reinterpret_cast<Element_1405B7050*>(g_0000000141A85EF0), reinterpret_cast<Element_1405B7050*>(g_0000000141A85EF0 + g_0000000141A85EF8));
    if (!(g_0000000141A85F00 & 0x8000000000000000ULL))
    {
        Element_1415B6120* pData = g_0000000141A85EF0;
        sub_0000000140BB4BD0()->Free(pData);
        g_0000000141A85EF0 = nullptr;
    }
}
