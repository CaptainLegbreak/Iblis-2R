struct Metrics_140AE2E80
{
    char aPad[0x28];
};
struct Reader_140AE2E80
{
    char pad_0000[0x30];
    Metrics_140AE2E80 tMetrics;             // 0x30
    void* aStore[2];                        // 0x58
    bool bTruncated;                        // 0x68
};
void sub_0000000140AEF300(Metrics_140AE2E80* pMetrics, void* pUnused, const char* szName, unsigned int nUnused, float fValue);   // 0x0000000140AEF300
// iblis: differs this unit's own types for the same values
void sub_0000000140AE2D70(void* pStore, const void* pKey, const void* pRequest, unsigned int nRead);   // 0x0000000140AE2D70
// iblis: differs this unit's own types for the same values

// Counts a truncated read and notes how much of the key was read, when the reader is told to.
// 0x0000000140AE2E80
void sub_0000000140AE2E80(Reader_140AE2E80* pReader, const void* pKey, const void* pRequest, unsigned int nRead)
{
    if (pReader && pReader->bTruncated)
    {
        sub_0000000140AEF300(&pReader->tMetrics, nullptr, "dynamic_container.read_truncated.count", 0, 1.0f);
        sub_0000000140AE2D70(pReader->aStore, pKey, pRequest, nRead);
    }
}
