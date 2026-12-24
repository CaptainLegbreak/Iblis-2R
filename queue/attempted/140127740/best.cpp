#pragma pack(push, 1)
struct Entry_1405A1630
{
    int n00;                                // 0x00
    int nRecord;                            // 0x04
    int n08;                                // 0x08
    void* pKey;                             // 0x0C
    char aUnk14[0x24 - 0x14];
    int n24;                                // 0x24
};
#pragma pack(pop)

extern Entry_1405A1630** g_0000000141D23060;   // 0x0000000141D23060
extern unsigned long long g_0000000141D23068;   // 0x0000000141D23068
extern void* g_pShakeSound;   // 0x0000000141DEBAE8
void* sub_00000001400F0180(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
// iblis: differs it returns the sound's key, which this function stores
void StopEntry(Entry_1405A1630* pEntry);   // 0x00000001400EE210

inline void SOUNDINST_SetValue(void* pKey, int nValue)
{
    if (!pKey)
        return;
    Entry_1405A1630** ppEnd = g_0000000141D23060 + g_0000000141D23068;
    for (Entry_1405A1630** pp = g_0000000141D23060; pp != ppEnd; ++pp)
    {
        Entry_1405A1630* pEntry = *pp;
        if (pEntry->pKey == pKey)
        {
            pEntry->n24 = nValue;
            return;
        }
    }
}

inline int SOUNDINST_GetValue(void* pKey)
{
    if (!pKey)
        return 0;
    Entry_1405A1630** ppEnd = g_0000000141D23060 + g_0000000141D23068;
    for (Entry_1405A1630** pp = g_0000000141D23060; pp != ppEnd; ++pp)
    {
        Entry_1405A1630* pEntry = *pp;
        if (pEntry->pKey == pKey)
            return pEntry->n24;
    }
    return 0;
}

inline void SOUNDINST_StopSound(void* pKey)
{
    if (!pKey)
        return;
    Entry_1405A1630** ppEnd = g_0000000141D23060 + g_0000000141D23068;
    for (Entry_1405A1630** pp = g_0000000141D23060; pp != ppEnd; ++pp)
    {
        Entry_1405A1630* pEntry = *pp;
        if (pEntry->pKey == pKey)
        {
            StopEntry(pEntry);
            return;
        }
    }
}

// VIEW_UpdateShakeSound (Iblis-Codex): keeps the earthquake sound at the volume of the shaking, in steps of six, and
// starts and stops it.
// 0x0000000140127740
void sub_0000000140127740(int nIntensity)
{
    int nVolume = nIntensity * 0xFF / 20;
    nVolume = nVolume > 0 ? nVolume : 0;
    if (nVolume >= 0xFF)
        nVolume = 0xFF;
    if (nVolume && !g_pShakeSound)
    {
        g_pShakeSound = sub_00000001400F0180(0x1C4, nullptr, nullptr, nullptr, false);
        if (!g_pShakeSound)
            return;
        SOUNDINST_SetValue(g_pShakeSound, 0);
    }
    if (!g_pShakeSound)
        return;
    const int nCurrent = SOUNDINST_GetValue(g_pShakeSound);
    if (nVolume == nCurrent)
        return;
    int nNew;
    if (nVolume > nCurrent)
    {
        nNew = nCurrent + 6;
        if (nVolume < nNew)
            nNew = nVolume;
    }
    else
    {
        nNew = nCurrent - 6;
        if (nVolume > nNew)
            nNew = nVolume;
    }
    if (nNew)
    {
        SOUNDINST_SetValue(g_pShakeSound, nNew);
        return;
    }
    SOUNDINST_StopSound(g_pShakeSound);
    g_pShakeSound = nullptr;
}
