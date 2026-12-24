struct Obj_140922130
{
    void Step1(void* pArg2, void* pValue);   // 0x0000000140923820
    void Step2(void* pValue);                // 0x0000000140925030
    void Step3(void* pUnused, void* pValue); // 0x0000000140925430
    void Run(void* pArg2, void* pValue);
};

// 0x0000000140922130
void Obj_140922130::Run(void* pArg2, void* pValue)
{
    Step1(pArg2, pValue);
    Step2(pValue);
    Step3(nullptr, pValue);
}
