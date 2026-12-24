void sub_0000000140775140(void* pPtr);   // 0x0000000140775140
// iblis: differs autogen tail-call thunk omitted rcx parameter
void* sub_0000000141250D50(const void* pData, int nSize, int nFlags, int* pOut1, int* pOut2, void* pArg6);   // 0x0000000141250D50

struct Holder_14130A520
{
    void* p0;
    void* p8;

    void Clear()
    {
        if (p0)
        {
            sub_0000000140775140(p0);
            p0 = nullptr;
        }
        if (p8)
        {
            sub_0000000140775140(p8);
            p8 = nullptr;
        }
    }
};

// 0x000000014130A520
bool sub_000000014130A520(Holder_14130A520* pThis, const void* pData, int nSize)
{
    pThis->Clear();
    pThis->Clear();

    int nOut1;
    int nOut2;
    void* pResult = sub_0000000141250D50(pData, nSize, 0, &nOut1, &nOut2, nullptr);
    pThis->p0 = pResult;
    return pResult != nullptr;
}
