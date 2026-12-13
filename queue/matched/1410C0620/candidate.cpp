void sub_00000001410C0150(void* pResult, void* pB, void* pC, void* pD, int nE);   // 0x00000001410C0150

// 0x00000001410C0620
void* sub_00000001410C0620(void* pResult, void* pB, void* pC, void* pD, int nE)
{
    sub_00000001410C0150(pResult, pB, pC, pD, nE);
    return pResult;
}
