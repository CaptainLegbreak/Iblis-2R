void sub_00000001407E6260(void* pPtr);   // 0x00000001407E6260
// iblis: differs autogen tail-call thunk omitted rcx parameter
void* sub_00000001412D58A0(const void* pData, int nSize, int nFlags, int* pOut1, int* pOut2, void* pArg6);   // 0x00000001412D58A0

struct Holder_141399380
{
    void* p0;
    void* p8;

    void Clear()
    {
        if (p0)
        {
            sub_00000001407E6260(p0);
            p0 = nullptr;
        }
        if (p8)
        {
            sub_00000001407E6260(p8);
            p8 = nullptr;
        }
    }
};

// 0x0000000141399380
bool sub_0000000141399380(Holder_141399380* pThis, const void* pData, int nSize)
{
    pThis->Clear();
    pThis->Clear();

    int nOut1;
    int nOut2;
    void* pResult = sub_00000001412D58A0(pData, nSize, 0, &nOut1, &nOut2, nullptr);
    pThis->p0 = pResult;
    return pResult != nullptr;
}
