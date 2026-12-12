struct Inner_140297750
{
    int n;
    void sub_0000000140296AE0(void* pA, void* pB, int nC);   // 0x0000000140296AE0
};
struct Obj_140297750
{
    void* vtbl;
    Inner_140297750 inner;
    void sub_0000000140297750(void* const& pA, void* const& pB, const int& nC);
};

// 0x0000000140297750
void Obj_140297750::sub_0000000140297750(void* const& pA, void* const& pB, const int& nC)
{
    inner.sub_0000000140296AE0(pA, pB, nC);
}
