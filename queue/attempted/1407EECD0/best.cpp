struct Pair_1407EED70
{
    void* p0;   // 0x00
    void* p8;   // 0x08

    Pair_1407EED70(const Pair_1407EED70& tOther)
        : p0(0), p8(0)
    {
        p8 = tOther.p8;
        p0 = tOther.p0;
    }
};

struct Settings_1407EED70
{
    unsigned int nFlags;        // 0x00
    char pad04[0x4];
    Pair_1407EED70 tPair08;     // 0x08
    Pair_1407EED70 tPair18;     // 0x18
    Pair_1407EED70 tPair28;     // 0x28
    Pair_1407EED70 tPair38;     // 0x38
    void* p48;                  // 0x48
    int n50;                    // 0x50
    char pad54[0x4];
    void* p58;                  // 0x58
    void* p60;                  // 0x60
};

void sub_00000001407EED70(Settings_1407EED70* pThis, const Settings_1407EED70* pOther);   // 0x00000001407EED70

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// Copies the settings, then merges the overrides over the copy.
// 0x00000001407EECD0
Settings_1407EED70* sub_00000001407EECD0(Settings_1407EED70* pResult, const Settings_1407EED70* pBase, const Settings_1407EED70* pOverrides)
{
    new (pResult) Settings_1407EED70(*pBase);
    sub_00000001407EED70(pResult, pOverrides);
    return pResult;
}
