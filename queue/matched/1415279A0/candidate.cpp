struct Element_140548580;
// 0x00000001415279A0  lane 2r-djd1
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_1415279A0 { unsigned char aData[0x18]; };

void sub_0000000140548580(Element_140548580* pFirst, Element_140548580* pLast);   // 0x0000000140548580
extern Element_1415279A0* g_0000000141996CF0;   // 0x0000000141996CF0
extern unsigned long long g_0000000141996CF8;   // 0x0000000141996CF8
extern unsigned long long g_0000000141996D00;   // 0x0000000141996D00

// 0x00000001415279A0
void sub_00000001415279A0()
{
    sub_0000000140548580(reinterpret_cast<Element_140548580*>(g_0000000141996CF0), reinterpret_cast<Element_140548580*>(g_0000000141996CF0 + g_0000000141996CF8));
    if (!(g_0000000141996D00 & 0x8000000000000000ULL))
    {
        Element_1415279A0* pData = g_0000000141996CF0;
        sub_0000000140B3AC60()->Free(pData);
        g_0000000141996CF0 = nullptr;
    }
}
