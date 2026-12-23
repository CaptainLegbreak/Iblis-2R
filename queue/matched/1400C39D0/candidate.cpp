extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Record_14025BCE0
{
    char pad000[0x144];
    unsigned char nPanel;                   // 0x144
};
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
bool sub_00000001400A03E0(int nId);   // 0x00000001400A03E0
void sub_00000001400A0E00(int, int);   // 0x00000001400A0E00
void sub_000000014015F210(void* pContext, unsigned long long nValue);   // 0x000000014015F210
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
unsigned long long sub_00000001400649B0(const char*, unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*, const void*, unsigned long long); // 0x00000001406577E0
struct Message_1400C39D0 { unsigned long long target, action; void* data; bool flag; };
struct UI { void** table; };
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18


struct Unit_1400C39D0
{
    int nType;                              // 0x00
    unsigned int nClassId;                  // 0x04
    char pad008[0x1BD - 0x08];
    unsigned char nVersion;                 // 0x1BD
};

// Opens the item's panel for a unit: units whose record names a panel below 10 switch to it (through the UI
// switcher message when the HD UI is up, else directly) unless panel 1 is already open; returns false otherwise.
// 0x00000001400C39D0
bool sub_00000001400C39D0(Unit_1400C39D0* pUnit)
{
    const unsigned char nVersion = !pUnit ? 0 : pUnit->nVersion;
    const unsigned int nClassId = !pUnit ? -1 : pUnit->nClassId;
    Record_14025BCE0* pRecord = sub_000000014025BCE0(nVersion, nClassId);
    if (pRecord->nPanel < 10)
    {
    if (!sub_00000001400A03E0(1))
    {
        if (g_0000000141EBE4B7)
        {
            auto action = sub_00000001400649B0("penPanel", 0xaf64024c86022d1eull);
            auto target = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
            Message_1400C39D0 m;
            m.data = nullptr;
            m.flag = true;
            m.target = target;
            m.action = action;
            sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m), "UISwitcher", 0xB);
            m.flag = true;
            if (g_0000000141EF6910)
            {
                using Dispatch = void(*)(UI*, Message_1400C39D0*);
                reinterpret_cast<Dispatch>(g_0000000141EF6910->table[4])(g_0000000141EF6910, &m);
            }
            if (m.data)
            {
                using Free = void(*)(void*, void*);
                auto a = reinterpret_cast<void***>((char*)&g_0000000141A87F18);
                reinterpret_cast<Free>((*a)[4])(a, m.data);
            }
        }
        else
        {
            sub_00000001400A0E00(1, 0);
        }
    }
    sub_000000014015F210((void*)(unsigned long long)pRecord->nPanel, (unsigned long long)pUnit);
    return true;
    }
    return false;
}
