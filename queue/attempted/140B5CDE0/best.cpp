struct Metrics_140B5CDE0
{
    char aPad[0x28];
};
struct Reader_140B5CDE0
{
    char pad_0000[0x30];
    Metrics_140B5CDE0 tMetrics;             // 0x30
    void* aStore[2];                        // 0x58
    bool bTruncated;                        // 0x68
};
void sub_0000000140B69270(Metrics_140B5CDE0* pMetrics, void* pUnused, const char* szName, unsigned int nUnused, float fValue);   // 0x0000000140B69270
// iblis: differs this unit's own types for the same values
void sub_0000000140B5CCD0(void* pStore, const void* pKey, const void* pRequest, unsigned int nRead);   // 0x0000000140B5CCD0
// iblis: differs this unit's own types for the same values

// Counts a truncated read and notes how much of the key was read, when the reader is told to.
// 0x0000000140B5CDE0
void sub_0000000140B5CDE0(Reader_140B5CDE0* pReader, const void* pKey, const void* pRequest, unsigned int nRead)
{
    if (pReader && pReader->bTruncated)
    {
        sub_0000000140B69270(&pReader->tMetrics, nullptr, "dynamic_container.read_truncated.count", 0, 1.0f);
        sub_0000000140B5CCD0(pReader->aStore, pKey, pRequest, nRead);
    }
}
