struct Object_140136FB0;
struct List_1402E08A0;

struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

void sub_0000000140136FB0(Object_140136FB0* pObject);   // 0x0000000140136FB0
void sub_000000014014AE80(int nId, int nMode, unsigned short nValue);   // 0x000000014014AE80
void sub_00000001402E08A0(List_1402E08A0* pList);   // 0x00000001402E08A0
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
extern Object_140136FB0* g_0000000141ED9E20;   // 0x0000000141ED9E20
extern List_1402E08A0* g_0000000141ED9E28;   // 0x0000000141ED9E28
extern int g_0000000141ED9DDC;   // 0x0000000141ED9DDC
extern unsigned short g_0000000141ED9DE8;   // 0x0000000141ED9DE8
extern int g_0000000141ED9E00;   // 0x0000000141ED9E00

// Releases the module's object, stops its active entry and frees its list.
// 0x000000014013D6E0
void sub_000000014013D6E0()
{
    if (g_0000000141ED9E20)
    {
        sub_0000000140136FB0(g_0000000141ED9E20);
        g_0000000141ED9E20 = 0;
    }
    if (g_0000000141ED9E00)
    {
        sub_000000014014AE80(g_0000000141ED9DDC, 2, g_0000000141ED9DE8);
        g_0000000141ED9E00 = 0;
    }
    if (List_1402E08A0* pList = g_0000000141ED9E28)
    {
        sub_00000001402E08A0(pList);
        sub_00000001407D0100();
        reinterpret_cast<IAllocator*>((char*)&allocator)->Free(pList);
        g_0000000141ED9E28 = 0;
    }
}
