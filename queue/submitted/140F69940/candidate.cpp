void* sub_00000001407E3970(void* pValue); // 0x00000001407E3970
// iblis: differs called as a plain function on the raw slot; its definition is a constructor, which returns its object

struct Slot_140F69940
{
    void* pValue; // 0x00

    Slot_140F69940()
    {
        sub_00000001407E3970(this);
    }
};

struct Storage_140F69940
{
    void* p00; // 0x00
    void* p08; // 0x08

    Storage_140F69940()
        : p00(nullptr), p08(nullptr)
    {
    }
};

struct Object_140F69940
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
    Storage_140F69940* pStorage; // 0x60
    Slot_140F69940 aSlots[2];    // 0x68
    void* p78;                   // 0x78
    void* p80;                   // 0x80
    Storage_140F69940 tStorage;  // 0x88

    Object_140F69940()
        : nState(0), p08(nullptr), p10(nullptr), p18(nullptr), p20(nullptr), p28(nullptr), p30(nullptr),
          p38(nullptr), p40(nullptr), p48(nullptr), n50(0), p58(nullptr), pStorage(&tStorage), p78(nullptr), p80(nullptr)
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
// 0x0000000140F69940
Object_140F69940* sub_0000000140F69940(Object_140F69940* pThis, long long u1_, long long u2_, long long u3_)
{
    pThis->Object_140F69940::Object_140F69940();
    return pThis;
}
