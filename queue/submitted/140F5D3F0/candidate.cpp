void* sub_0000000140646620(void* pValue); // 0x0000000140646620
// iblis: differs called as a plain function on the raw slot; its definition is a constructor, which returns its object

struct Slot_140F5D3F0
{
    char aData[0x50];

    Slot_140F5D3F0()
    {
        sub_0000000140646620(this);
    }
};

struct Storage_140F5D3F0
{
    void* p00; // 0x00
    void* p08; // 0x08

    Storage_140F5D3F0()
        : p00(nullptr), p08(nullptr)
    {
    }
};

struct Object_140F5D3F0
{
    int nState;                  // 0x00
    void* p08;                   // 0x08
    void* p10;                   // 0x10
    void* p18;                   // 0x18
    void* p20;                   // 0x20
    void* p28;                   // 0x28
    void* p30;                   // 0x30
    void* p38;                   // 0x38
    void* p40;                   // 0x40
    void* p48;                   // 0x48
    int n50;                     // 0x50
    void* p58;                   // 0x58
    Storage_140F5D3F0* pStorage; // 0x60
    Slot_140F5D3F0 aSlots[2];    // 0x68
    int n108 = 0;                // 0x108
    char pad10C[0x158 - 0x10C];
    Storage_140F5D3F0 tStorage;  // 0x158

    Object_140F5D3F0()
        : nState(0), p08(nullptr), p10(nullptr), p18(nullptr), p20(nullptr), p28(nullptr), p30(nullptr),
          p38(nullptr), p40(nullptr), p48(nullptr), n50(0), p58(nullptr), pStorage(&tStorage)
    {
    }
};

inline void* operator new(unsigned long long, void* pWhere)
{
    return pWhere;
}

// Constructor: clears the header fields, points +0x60 at the inline storage, constructs the two slots, then clears
// the storage.
// The parameters named u<n>_ are never read: they are inferred from the register choice alone.
// 0x0000000140F5D3F0
Object_140F5D3F0* sub_0000000140F5D3F0(Object_140F5D3F0* pThis, long long u1_, long long u2_, long long u3_)
{
    pThis->Object_140F5D3F0::Object_140F5D3F0();
    return pThis;
}
