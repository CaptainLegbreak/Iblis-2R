#pragma pack(push, 1)
struct Entry_140610610
{
    int n00;                                // 0x00
    int nRecord;                            // 0x04
    int n08;                                // 0x08
    void* pKey;                             // 0x0C
    char aUnk14[0x24 - 0x14];
    int n24;                                // 0x24
};
#pragma pack(pop)

extern Entry_140610610** g_0000000141E122A0;   // 0x0000000141E122A0
extern unsigned long long g_0000000141E122A8;   // 0x0000000141E122A8
extern void* g_pShakeSound;   // 0x0000000141EDAD88
void* sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530
// iblis: differs it returns the sound's key, which this function stores
void StopEntry(Entry_140610610* pEntry);   // 0x000000014010D5D0

inline void SOUNDINST_SetValue(void* pKey, int nValue)
{
    if (!pKey)
        return;
    Entry_140610610** ppEnd = g_0000000141E122A0 + g_0000000141E122A8;
    for (Entry_140610610** pp = g_0000000141E122A0; pp != ppEnd; ++pp)
    {
        Entry_140610610* pEntry = *pp;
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
    Entry_140610610** ppEnd = g_0000000141E122A0 + g_0000000141E122A8;
    for (Entry_140610610** pp = g_0000000141E122A0; pp != ppEnd; ++pp)
    {
        Entry_140610610* pEntry = *pp;
        if (pEntry->pKey == pKey)
            return pEntry->n24;
    }
    return 0;
}

inline void SOUNDINST_StopSound(void* pKey)
{
    if (!pKey)
        return;
    Entry_140610610** ppEnd = g_0000000141E122A0 + g_0000000141E122A8;
    for (Entry_140610610** pp = g_0000000141E122A0; pp != ppEnd; ++pp)
    {
        Entry_140610610* pEntry = *pp;
        if (pEntry->pKey == pKey)
        {
            StopEntry(pEntry);
            return;
        }
    }
}

// VIEW_UpdateShakeSound (Iblis-Codex): keeps the earthquake sound at the volume of the shaking, in steps of six, and
// starts and stops it.
// 0x00000001401527C0
void sub_00000001401527C0(int nIntensity)
{
    int nVolume = nIntensity * 0xFF / 20;
    nVolume = nVolume > 0 ? nVolume : 0;
    if (nVolume >= 0xFF)
        nVolume = 0xFF;
    if (nVolume && !g_pShakeSound)
    {
        g_pShakeSound = sub_000000014010F530(0x1C4, nullptr, nullptr, nullptr, false);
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
