// 0x00000001407EBBC0  lane 2r-djd1
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

class System_1407EBBC0
{
public:
    virtual void Destruct(int nFlags);      // slot 0
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void Shutdown();                // slot 0xE8
};

extern System_1407EBBC0* g_0000000141DEA128;   // 0x0000000141DEA128

// 0x00000001407EBBC0
void sub_00000001407EBBC0()
{
    g_0000000141DEA128->Shutdown();
    System_1407EBBC0* pSystem = g_0000000141DEA128;
    if (pSystem)
    {
        pSystem->Destruct(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pSystem, 0);
        else
            sub_00000001407E3030(pSystem, 0);
    }
    g_0000000141DEA128 = nullptr;
}
