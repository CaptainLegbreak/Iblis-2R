struct Result_140B342A0
{
    int nIndex;                             // 0x00
    int* pLink;                             // 0x08
};

struct Map_140B342A0;
void sub_0000000140B34440(Map_140B342A0* pMap, Result_140B342A0* pResult, const unsigned long long* pKey);   // 0x0000000140B34440

struct Map_140B342A0
{
    int* pBuckets;                          // 0x00

    bool Erase(const unsigned long long* pKey);
};

// Placeholder to log a compile: the real function is longer than the listed length (see NOTES.md).
// 0x0000000140B342A0
bool Map_140B342A0::Erase(const unsigned long long* pKey)
{
    if (!pBuckets)
        return false;
    Result_140B342A0 tResult;
    sub_0000000140B34440(this, &tResult, pKey);
    return tResult.nIndex != -1;
}
