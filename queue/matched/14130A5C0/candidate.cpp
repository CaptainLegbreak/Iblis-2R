int sub_000000014125FAE0(const void* pCode, const void* pExtra, const char* pSubject, int nLength, int nStartOffset, int nOptions, int* pOffsets, int nOffsets);   // 0x000000014125FAE0

class sub_000000014130A6A0
{
public:
    sub_000000014130A6A0();   // 0x000000014130A6A0

    int m_nFirst;                   // +0x00
    int m_nSecond;                  // +0x04
};

struct Regex_14130A5C0
{
    const void* pCode;              // 0x00
    const void* pExtra;             // 0x08
};

// Runs the compiled expression over the subject; without room for the caller's captures it uses its own three pairs.
// 0x000000014130A5C0
int sub_000000014130A5C0(const Regex_14130A5C0* pRegex, const char* pSubject, unsigned long long nLength, void* p4, void* p5, sub_000000014130A6A0* pMatches, unsigned long long nMatches)
{
    if (pMatches && nMatches)
        return sub_000000014125FAE0(pRegex->pCode, pRegex->pExtra, pSubject, (int)nLength, 0, 0, (int*)pMatches, (int)nMatches * 2);
    sub_000000014130A6A0 aMatches[3];
    return sub_000000014125FAE0(pRegex->pCode, pRegex->pExtra, pSubject, (int)nLength, 0, 0, (int*)aMatches, 6);
}
