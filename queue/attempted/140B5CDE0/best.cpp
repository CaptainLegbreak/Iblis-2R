// When the reader is in truncated mode, counts a truncated-count read, then reads the count through the inner reader.
void sub_0000000140B69270(void* pMetrics, void* pSource, const char* szName, void* pTags, float fValue);   // 0x0000000140B69270
void sub_0000000140B5CCD0(void* pReader, void* pBuffer, void* pCount, int nFlags);   // 0x0000000140B5CCD0

struct Reader_140B5CDE0
{
    unsigned char pad00[0x30];
    unsigned char metrics[0x58 - 0x30];     // 0x30
    unsigned char inner[0x68 - 0x58];       // 0x58
    bool bTruncated;                        // 0x68
};

// 0x0000000140B5CDE0
void sub_0000000140B5CDE0(Reader_140B5CDE0* pThis, void* pBuffer, void* pCount, void* pFlags)
{
    if (!pThis)
        return;
    if (pThis->bTruncated)
    {
        sub_0000000140B69270(pThis->metrics, pBuffer, "dynamic_container.read_truncated.count", pFlags, 1.0f);
        sub_0000000140B5CCD0(pThis->inner, pBuffer, pCount, static_cast<int>(reinterpret_cast<unsigned long long>(pFlags)));
    }
}
