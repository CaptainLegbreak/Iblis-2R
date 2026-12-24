struct Obj_140994D00
{
    void Step1(void* pArg2, void* pValue);   // 0x00000001409963F0
    void Step2(void* pValue);                // 0x0000000140997C00
    void Step3(void* pUnused, void* pValue); // 0x0000000140998000
    void Run(void* pArg2, void* pValue);
};

// non-original: stands for inlined code whose byte buffer the compiler dropped again; it frees the home slots as the original has them.
__forceinline void DroppedBuffer_140994D00(int n) { char aBuffer[16]; aBuffer[n & 15] = 0; }

// 0x0000000140994D00
void Obj_140994D00::Run(void* pArg2, void* pValue)
{
    DroppedBuffer_140994D00(3);
    Step1(pArg2, pValue);
    Step2(pValue);
    Step3(nullptr, pValue);
}
