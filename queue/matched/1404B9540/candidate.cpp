extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)(void));

// iblis: differs the registry's constructor; LTCG folded its constant this, so the call passes nothing
void sub_0000000140135760();   // 0x0000000140135760
void sub_00000001415222E0();   // 0x00000001415222E0

struct Table_1634B0
{
    unsigned char aUnknown00[0x1C8];
};
void sub_0000000140137220(Table_1634B0* pEntry);   // 0x0000000140137220

struct Registry_1404B9540
{
    Table_1634B0 aEntries[8];    // 0x000
    void* pData[4];                 // 0xE40

    // Constructs the registry and registers its exit-time destructor.
    Registry_1404B9540()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

struct Instance_14152C930
{
    unsigned char aUnknown0000[0xEED8];
    int nSelected;                  // 0xEEE8
};
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

inline Registry_1404B9540* GetRegistry_1404B9540()
{
    static Registry_1404B9540 s_registry;
    return &s_registry;
}

// Resets the eight entries of the registry and the selection; returns false.
// 0x00000001404B9540
bool sub_00000001404B9540()
{
    for (Table_1634B0& tEntry : GetRegistry_1404B9540()->aEntries)
        sub_0000000140137220(&tEntry);
    sub_00000001407EA880()->nSelected = -1;
    return false;
}
