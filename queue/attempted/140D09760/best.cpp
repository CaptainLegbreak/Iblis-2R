// Runs the virtual step at slot 7 on every child whose flag at +0x50 is set, publishes the 16-byte value at +0x88 to
// g_0000000141EDAE30, hands g_0000000141EDADD0 to 0x14015FA50, and clears the value.
struct Child_140D09760
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Step();
    char aUnk08[0x50 - 0x08];
    bool bActive;                           // 0x50
};

struct Children_140D09760
{
    Child_140D09760** ppData;
    unsigned long long nSize;

    Child_140D09760** begin() { return ppData; }
    Child_140D09760** end() { return ppData + nSize; }
};

struct Value_140D09760
{
    void* p00;
    void* p08;
};

extern void* g_0000000141EDADD0;   // 0x0000000141EDADD0
extern Value_140D09760 g_0000000141EDAE30;   // 0x0000000141EDAE30
void sub_000000014015FA50(void* pArg);   // 0x000000014015FA50

struct Object_140D09760
{
    char aUnk00[0x58];
    Children_140D09760 tChildren;           // 0x58
    char aUnk68[0x88 - 0x68];
    Value_140D09760 tValue;                 // 0x88

    void Flush();
};

// 0x0000000140D09760
void Object_140D09760::Flush()
{
    for (Child_140D09760* pChild : tChildren)
    {
        if (pChild->bActive)
            pChild->Step();
    }
    g_0000000141EDAE30 = tValue;
    sub_000000014015FA50(g_0000000141EDADD0);
    tValue.p00 = nullptr;
    tValue.p08 = nullptr;
}
