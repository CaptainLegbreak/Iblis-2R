extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)(void));

// iblis: differs the registry's constructor; LTCG folded its constant this, so the call passes nothing
void sub_00000001401619A0();   // 0x00000001401619A0
void sub_00000001415B0A60();   // 0x00000001415B0A60

struct Table_1634B0
{
    unsigned char aUnknown00[0x1C8];
};
void sub_00000001401634B0(Table_1634B0* pEntry);   // 0x00000001401634B0

struct Registry_140527E20
{
    Table_1634B0 aEntries[8];    // 0x000
    void* pData[4];                 // 0xE40

    // Constructs the registry and registers its exit-time destructor.
    Registry_140527E20()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

struct Instance_1415BB0D0
{
    unsigned char aUnknown0000[0xEEE8];
    int nSelected;                  // 0xEEE8
};
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30

inline Registry_140527E20* GetRegistry_140527E20()
{
    static Registry_140527E20 s_registry;
    return &s_registry;
}

// Resets the eight entries of the registry and the selection; returns false.
// 0x0000000140527E20
bool sub_0000000140527E20()
{
    for (Table_1634B0& tEntry : GetRegistry_140527E20()->aEntries)
        sub_00000001401634B0(&tEntry);
    sub_000000014085BA30()->nSelected = -1;
    return false;
}
