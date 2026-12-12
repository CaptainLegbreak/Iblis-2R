struct Settings_140B44600
{
    char _pad00[0xB0];
    long long nTimeout;             // 0xB0
};

// 0x0000000140B44600
int sub_0000000140B44600(void* pUnused, int nSeconds, Settings_140B44600* pSettings)
{
    long long nMicroseconds = (long long)nSeconds * 1000000;
    if (nMicroseconds < 1000000)
    {
        pSettings->nTimeout = 1000000;
        return 0;
    }
    if (nMicroseconds > 1000000000)
    {
        nMicroseconds = 1000000000;
    }
    pSettings->nTimeout = nMicroseconds;
    return 0;
}
