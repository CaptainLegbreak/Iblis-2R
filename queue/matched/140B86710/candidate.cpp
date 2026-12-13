struct Result_140B86710
{
    void* pUnused;                          // 0x00
    void* pMatch;                           // 0x08
};

bool sub_0000000140B864B0(void* pCandidate, void* pKey);   // 0x0000000140B864B0

// 0x0000000140B86710
int sub_0000000140B86710(void* pKey, void* pCandidate, Result_140B86710* pResult)
{
    if (sub_0000000140B864B0(pCandidate, pKey))
    {
        pResult->pMatch = pCandidate;
        return 1;
    }

    return 0;
}
