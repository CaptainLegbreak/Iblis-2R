struct Value1407FFFA0
{
    void* p0;
    int n8;
};
struct Obj14078EE80
{
    char pad0[0x28];
    void* p28;
    int n30;
};

// 0x000000014078EE80
Value1407FFFA0* sub_000000014078EE80(const Obj14078EE80* pThis, Value1407FFFA0* pResult)
{
    pResult->p0 = pThis->p28;
    pResult->n8 = pThis->n30;
    return pResult;
}
