typedef long long __time64_t;

__time64_t common_time(__time64_t* pTime);   // 0x000000014157A840

struct Zone_1402C32C0 { char aData[0x3E0]; };
struct Config_1402C4160
{
    __time64_t tStart;                      // 0x00
    char unk0x08[0x08];
    unsigned nZoneMinutes;                  // 0x10
    unsigned nBreakMinutes;                 // 0x14
    char unk0x18[0x220 - 0x18];
    Zone_1402C32C0* pZones;                 // 0x220
};
struct Object_1402C2620;

Config_1402C4160* sub_00000001402C2F80(__time64_t nTime, bool* pChanged);   // 0x00000001402C2F80
// iblis: differs the second argument is an optional out flag: 0x1402C2F80 tests it for null and stores a byte through it
void sub_00000001402C2420(void* pName, const char* szFormat, ...);   // 0x00000001402C2420
Object_1402C2620* sub_00000001402C2620();   // 0x00000001402C2620
unsigned sub_00000001402C2730(Object_1402C2620* pObject, Config_1402C4160* pConfig, int nDesecrateNum);   // 0x00000001402C2730

// Which schedule slot `nNow` falls in: floor((nNow - tStart) / period), or -1 before the schedule starts.
inline int GetSlot_1402C32C0(__time64_t nNow, __time64_t tStart, long long nPeriod)
{
    long long nSlot = (nNow - tStart) >= 0 ? (nNow - tStart) / nPeriod : (nNow - tStart - nPeriod + 1) / nPeriod;
    return (int)(nSlot > -1 ? nSlot : -1);
}

// The terror zone scheduled now: the config's slot for the current time, or null during a slot's break.
// 0x00000001402C32C0
Zone_1402C32C0* sub_00000001402C32C0(bool* pChanged)
{
    __time64_t nNow = common_time(nullptr);
    Config_1402C4160* pConfig = sub_00000001402C2F80(nNow, pChanged);
    if (!pConfig)
    {
        sub_00000001402C2420((void*)"Desecrate", "DesecrateGetCurrentScheduledZone - No config found.");
    }
    else
    {
        unsigned nPeriod = (pConfig->nZoneMinutes + pConfig->nBreakMinutes) * 60;
        int nDesecrateNum = GetSlot_1402C32C0(nNow, pConfig->tStart, nPeriod);
        if (nDesecrateNum < 0)
        {
            sub_00000001402C2420((void*)"Desecrate", "DesecrateGetCurrentScheduledZone - Negative desecrateNum %d.", nDesecrateNum);
            return nullptr;
        }
        if (pConfig->nBreakMinutes)
        {
            int nSlot = GetSlot_1402C32C0(nNow, pConfig->tStart, nPeriod);
            if (nSlot < 0)
            {
                sub_00000001402C2420((void*)"Desecrate", "sDesecrateGetCurrentZoneBreakStartTime - Attempting to get the break start time of desecrateNum %d.", nSlot);
            }
            else if (nNow >= nSlot * (long long)nPeriod + pConfig->tStart + (unsigned)(pConfig->nZoneMinutes * 60))
            {
                return nullptr;
            }
        }
        return &pConfig->pZones[sub_00000001402C2730(sub_00000001402C2620(), pConfig, nDesecrateNum)];
    }
}
