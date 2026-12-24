extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Record_140214DE0
{
    char pad000[0x144];
    unsigned char nPanel;                   // 0x144
};
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
bool sub_00000001400A03E0(int nId);   // 0x00000001400A03E0
void sub_0000000140090750(int, int);   // 0x0000000140090750
void sub_0000000140133CD0(void* pContext, unsigned long long nValue);   // 0x0000000140133CD0
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
unsigned long long sub_000000014005FAB0(const char*, unsigned long long); // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*, const void*, unsigned long long); // 0x00000001405E7EA0
struct Message_1400AC510 { unsigned long long target, action; void* data; bool flag; };
struct UI { void** table; };
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18


struct Unit_1400AC510
{
    int nType;                              // 0x00
    unsigned int nClassId;                  // 0x04
    char pad008[0x1BD - 0x08];
    unsigned char nVersion;                 // 0x1BD
};

// Opens the item's panel for a unit: units whose record names a panel below 10 switch to it (through the UI
// switcher message when the HD UI is up, else directly) unless panel 1 is already open; returns false otherwise.
// 0x00000001400AC510
bool sub_00000001400AC510(Unit_1400AC510* pUnit)
{
    const unsigned char nVersion = !pUnit ? 0 : pUnit->nVersion;
    const unsigned int nClassId = !pUnit ? -1 : pUnit->nClassId;
    Record_140214DE0* pRecord = sub_0000000140214DE0(nVersion, nClassId);
    if (pRecord->nPanel < 10)
    {
    if (!sub_00000001400A03E0(1))
    {
        if (g_0000000141DCF25F)
        {
            auto action = sub_000000014005FAB0("penPanel", 0xaf64024c86022d1eull);
            auto target = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
            Message_1400AC510 m;
            m.data = nullptr;
            m.flag = true;
            m.target = target;
            m.action = action;
            sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&m), "UISwitcher", 0xB);
            m.flag = true;
            if (g_0000000141E076A8)
            {
                using Dispatch = void(*)(UI*, Message_1400AC510*);
                reinterpret_cast<Dispatch>(g_0000000141E076A8->table[4])(g_0000000141E076A8, &m);
            }
            if (m.data)
            {
                using Free = void(*)(void*, void*);
                auto a = reinterpret_cast<void***>((char*)&g_0000000141998D18);
                reinterpret_cast<Free>((*a)[4])(a, m.data);
            }
        }
        else
        {
            sub_0000000140090750(1, 0);
        }
    }
    sub_0000000140133CD0((void*)(unsigned long long)pRecord->nPanel, (unsigned long long)pUnit);
    return true;
    }
    return false;
}
