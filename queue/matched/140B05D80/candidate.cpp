long long sub_0000000140B04DD0(void* p1, void* p2, void* p3, bool* pFlag);   // 0x0000000140B04DD0

// 0x0000000140B05D80
void sub_0000000140B05D80(void* p1, void* p2, void* p3, void* p4)
{
    void* pTarget = p4;
    long long nResult;
    do
    {
        bool bFlag = false;
        nResult = sub_0000000140B04DD0(pTarget, p1, p3, &bFlag);
    } while (nResult == -2);
}
