// 0x000000014114EBA0  true when 0x1411701D0 finds the expected value without an error
// D2R-only: calls the lookup with an error flag (cleared first); true only when no error was raised and the
// result is the second argument.

void* sub_00000001411701D0(void* pObject, void* pExpected, void* pArg, bool* pbError);   // 0x00000001411701D0

// 0x000000014114EBA0
bool sub_000000014114EBA0(void* pObject, void* pExpected, void* pArg)
{
    bool bError = false;
    void* pResult = sub_00000001411701D0(pObject, pExpected, pArg, &bError);
    return !bError && pResult == pExpected;
}
