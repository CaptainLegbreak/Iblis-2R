typedef long long __time64_t;

__time64_t common_time(__time64_t* pTime);   // 0x00000001414E7F94

struct Zone_14027A1D0 { char aData[0x3E0]; };
struct Config_14027B070
{
    __time64_t tStart;                      // 0x00
    char unk0x08[0x08];
    unsigned nZoneMinutes;                  // 0x10
    unsigned nBreakMinutes;                 // 0x14
    char unk0x18[0x220 - 0x18];
    Zone_14027A1D0* pZones;                 // 0x220
};
struct Object_140279540;

Config_14027B070* sub_0000000140279E90(__time64_t nTime, bool* pChanged);   // 0x0000000140279E90
// iblis: differs the second argument is an optional out flag: 0x140279E90 tests it for null and stores a byte through it
void sub_0000000140279340(void* pName, const char* szFormat, ...);   // 0x0000000140279340
Object_140279540* sub_0000000140279540();   // 0x0000000140279540
unsigned sub_0000000140279650(Object_140279540* pObject, Config_14027B070* pConfig, int nDesecrateNum);   // 0x0000000140279650

// Which schedule slot `nNow` falls in: floor((nNow - tStart) / period), or -1 before the schedule starts.
inline int GetSlot_14027A1D0(__time64_t nNow, __time64_t tStart, long long nPeriod)
{
    long long nSlot = (nNow - tStart) >= 0 ? (nNow - tStart) / nPeriod : (nNow - tStart - nPeriod + 1) / nPeriod;
    return (int)(nSlot > -1 ? nSlot : -1);
}

// The terror zone scheduled now: the config's slot for the current time, or null during a slot's break.
// 0x000000014027A1D0
Zone_14027A1D0* sub_000000014027A1D0(bool* pChanged)
{
    __time64_t nNow = common_time(nullptr);
    Config_14027B070* pConfig = sub_0000000140279E90(nNow, pChanged);
    if (!pConfig)
    {
        sub_0000000140279340((void*)"Desecrate", "DesecrateGetCurrentScheduledZone - No config found.");
    }
    else
    {
        unsigned nPeriod = (pConfig->nZoneMinutes + pConfig->nBreakMinutes) * 60;
        int nDesecrateNum = GetSlot_14027A1D0(nNow, pConfig->tStart, nPeriod);
        if (nDesecrateNum < 0)
        {
            sub_0000000140279340((void*)"Desecrate", "DesecrateGetCurrentScheduledZone - Negative desecrateNum %d.", nDesecrateNum);
            return nullptr;
        }
        if (pConfig->nBreakMinutes)
        {
            int nSlot = GetSlot_14027A1D0(nNow, pConfig->tStart, nPeriod);
            if (nSlot < 0)
            {
                sub_0000000140279340((void*)"Desecrate", "sDesecrateGetCurrentZoneBreakStartTime - Attempting to get the break start time of desecrateNum %d.", nSlot);
            }
            else if (nNow >= nSlot * (long long)nPeriod + pConfig->tStart + (unsigned)(pConfig->nZoneMinutes * 60))
            {
                return nullptr;
            }
        }
        return &pConfig->pZones[sub_0000000140279650(sub_0000000140279540(), pConfig, nDesecrateNum)];
    }
}
