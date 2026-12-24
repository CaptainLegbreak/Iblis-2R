struct Result_140B0C7A0
{
    void* pUnused;                          // 0x00
    void* pMatch;                           // 0x08
};

bool sub_0000000140B0C540(void* pCandidate, void* pKey);   // 0x0000000140B0C540

// 0x0000000140B0C7A0
int sub_0000000140B0C7A0(void* pKey, void* pCandidate, Result_140B0C7A0* pResult)
{
    if (sub_0000000140B0C540(pCandidate, pKey))
    {
        pResult->pMatch = pCandidate;
        return 1;
    }

    return 0;
}
