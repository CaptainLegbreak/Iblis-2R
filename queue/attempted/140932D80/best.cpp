// iblis: std:c++17
// Clears the owner's pools: resets every used slot (twice, as the original does), empties the slot list, then tells every listener to reset and empties the listener list.
extern int g_0000000141D38140;   // 0x0000000141D38140

struct Flags_140932D80
{
    unsigned char nValue;            // 0x00
    unsigned char nBits;             // 0x01
};

inline void ResetFlags_140932D80(Flags_140932D80* pFlags)
{
    if (pFlags)
    {
        pFlags->nBits &= 0xFC;
        pFlags->nValue = 0;
    }
}

struct Slot_140932D80
{
    void* p00;                       // 0x00
    void* pOwner;                    // 0x08
    int n10;                         // 0x10
    int n14;                         // 0x14
    int n18;                         // 0x18
    char _pad1c[0x28 - 0x1C];
    int n28;                         // 0x28
    int _pad2c;
    int n30;                         // 0x30
    Flags_140932D80 tFlags;          // 0x34
    unsigned char b36;               // 0x36
    char _pad37;
    void* p38;                       // 0x38
    void* p40;                       // 0x40
    void* p48;                       // 0x48
    int n50;                         // 0x50
    int n54;                         // 0x54
    unsigned char nState;            // 0x58

    __forceinline void Reset()
    {
        if (pOwner)
        {
            pOwner = nullptr;
            p00 = nullptr;
        }
        n10 = g_0000000141D38140;
        n14 = g_0000000141D38140;
        n18 = g_0000000141D38140;
        n28 = 0;
        n30 = 0;
        p38 = nullptr;
        b36 = 0;
        p40 = nullptr;
        p48 = nullptr;
        ResetFlags_140932D80(&tFlags);
        nState &= 0xFE;
        n50 = g_0000000141D38140;
        n54 = g_0000000141D38140;
    }
};

struct Listener_140932D80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Reset();
};

struct Owner_140932D80
{
    char _pad0[0x38];
    unsigned int n38;                // 0x38
    char _pad3c[4];
    unsigned int nListeners;         // 0x40
    char _pad44[4];
    Listener_140932D80** ppListeners;   // 0x48
    char _pad50[8];
    unsigned int nSlots;             // 0x58
    char _pad5c[4];
    Slot_140932D80** ppSlots;        // 0x60

    __forceinline void ResetSlots()
    {
        for (unsigned int i = 0; i < nSlots; ++i)
            ppSlots[i]->Reset();
    }

    void sub_0000000140932D80();
};

// 0x0000000140932D80
void Owner_140932D80::sub_0000000140932D80()
{
    ResetSlots();
    ResetSlots();
    nSlots = 0;
    for (unsigned int i = 0; i < nListeners; ++i)
        ppListeners[i]->Reset();
    n38 = 0;
    nListeners = 0;
}
