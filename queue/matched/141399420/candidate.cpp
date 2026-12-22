int sub_00000001412E4630(const void* pCode, const void* pExtra, const char* pSubject, int nLength, int nStartOffset, int nOptions, int* pOffsets, int nOffsets);   // 0x00000001412E4630

class sub_0000000141399500
{
public:
    sub_0000000141399500();   // 0x0000000141399500

    int m_nFirst;                   // +0x00
    int m_nSecond;                  // +0x04
};

struct Regex_141399420
{
    const void* pCode;              // 0x00
    const void* pExtra;             // 0x08
};

// Runs the compiled expression over the subject; without room for the caller's captures it uses its own three pairs.
// 0x0000000141399420
int sub_0000000141399420(const Regex_141399420* pRegex, const char* pSubject, unsigned long long nLength, void* p4, void* p5, sub_0000000141399500* pMatches, unsigned long long nMatches)
{
    if (pMatches && nMatches)
        return sub_00000001412E4630(pRegex->pCode, pRegex->pExtra, pSubject, (int)nLength, 0, 0, (int*)pMatches, (int)nMatches * 2);
    sub_0000000141399500 aMatches[3];
    return sub_00000001412E4630(pRegex->pCode, pRegex->pExtra, pSubject, (int)nLength, 0, 0, (int*)aMatches, 6);
}
