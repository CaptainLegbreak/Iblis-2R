struct Value1407FFFA0
{
    void* p0;
    int n8;
};
struct Obj1407FFFA0
{
    char pad0[0x28];
    void* p28;
    int n30;
};

// 0x00000001407FFFA0
Value1407FFFA0* sub_00000001407FFFA0(const Obj1407FFFA0* pThis, Value1407FFFA0* pResult)
{
    pResult->p0 = pThis->p28;
    pResult->n8 = pThis->n30;
    return pResult;
}
