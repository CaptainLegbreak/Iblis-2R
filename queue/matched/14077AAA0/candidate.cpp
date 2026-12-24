// 0x000000014077AAA0  lane 2r-djd1
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

class System_14077AAA0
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

extern System_14077AAA0* g_0000000141CFAF20;   // 0x0000000141CFAF20

// 0x000000014077AAA0
void sub_000000014077AAA0()
{
    g_0000000141CFAF20->Shutdown();
    System_14077AAA0* pSystem = g_0000000141CFAF20;
    if (pSystem)
    {
        pSystem->Destruct(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pSystem, 0);
        else
            sub_0000000140771F10(pSystem, 0);
    }
    g_0000000141CFAF20 = nullptr;
}
