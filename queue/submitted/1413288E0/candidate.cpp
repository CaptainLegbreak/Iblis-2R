struct Settings_1413288E0
{
    char pad000[0x178];         // 0x000
    long long nPrimary;         // 0x178
    long long nSecondary;       // 0x180
};

void sub_00000001407C1EE0(void* pOut, int nValue, const bool* pRaw);   // 0x00000001407C1EE0
// iblis: differs the caller leaves its third argument in r8 for this call, so the flag pointer is passed through here

class Option_1413288E0
{
public:
    void* pVtbl;                        // 0x00
    Settings_1413288E0* pSettings;      // 0x08

    void sub_00000001413288E0(void* pOut, const bool* pRaw, const bool* pPrimary);
};

// Writes the chosen duration in milliseconds, clamped to the int range.
// 0x00000001413288E0
void Option_1413288E0::sub_00000001413288E0(void* pOut, const bool* pRaw, const bool* pPrimary)
{
    long long nValue = pSettings->nSecondary;
    if (*pPrimary)
        nValue = pSettings->nPrimary;
    const unsigned long long nMilliseconds = nValue / 1000000;
    sub_00000001407C1EE0(pOut, nMilliseconds <= 0x7FFFFFFF ? (int)nMilliseconds : 0x7FFFFFFF, pRaw);
}
