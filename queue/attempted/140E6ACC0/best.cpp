#include <new>

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x0000000140771E50

extern const char g_00000001416C1478[];   // 0x00000001416C1478

struct Slot_140E6ACC0
{
    void* pValue;                           // 0x00
    int nValue;                             // 0x08

    __forceinline Slot_140E6ACC0() : pValue(nullptr), nValue(0) {}
};

struct Object_140E6ACC0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10 - 0x08];
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    char unk0x30[0x50 - 0x30];
    void* p50;                              // 0x50
    int n58;                                // 0x58
    void* p60;                              // 0x60
    void* p68;                              // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    void* p80;                              // 0x80
    void* p88;                              // 0x88
    void* p90;                              // 0x90
    void* p98;                              // 0x98
    char unk0xA0[0xA8 - 0xA0];
    void* pA8;                              // 0xA8
    void* pB0;                              // 0xB0
    void* pB8;                              // 0xB8
    bool bC0;                               // 0xC0
    char unk0xC1[0xC8 - 0xC1];
    char aSlots[0x20];                      // 0xC8
    void* pE8;                              // 0xE8
    void* pF0;                              // 0xF0
    void* pF8;                              // 0xF8

    __forceinline Object_140E6ACC0()
        : pVtbl(g_00000001416C1478), p10(nullptr), p18(nullptr), p20(nullptr), p28(nullptr), p50(nullptr), n58(0),
          p60(nullptr), p68(nullptr), p70(nullptr), p78(nullptr), p80(nullptr), p88(nullptr), p90(nullptr),
          p98(nullptr), pA8(nullptr), pB0(nullptr), pB8(nullptr), bC0(false)
    {
        Slot_140E6ACC0* pSlot = (Slot_140E6ACC0*)((unsigned long long)aSlots & ~7ull);
        for (int i = 0; i < 2; ++i, ++pSlot)
        {
            void* pMemory = pSlot;
            new (pMemory) Slot_140E6ACC0;
        }
        pE8 = nullptr;
        pF0 = nullptr;
        pF8 = nullptr;
    }

    static void* operator new(unsigned long long nSize) noexcept
    {
        if (g_0000000141CF8060)
            return g_0000000141CF8060(nSize, 8, 0);
        return sub_0000000140771E50(nSize, 8, 0);
    }
};

// Makes a new object.
// 0x0000000140E6ACC0
Object_140E6ACC0* sub_0000000140E6ACC0()
{
    return new Object_140E6ACC0;
}
