extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_000000014180A0A8[];   // 0x141800ED8
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct InlineString141426720
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};
struct D2Message141426720Strc
{
    const void* pVTable;
    InlineString141426720 Name;
    long long n30;
    ProtoString_1413B9650* p38;
    ProtoString_1413B9650* n40;
};

// 0x141426720
void* sub_000000014141426720(D2Message141426720Strc* pObject)
{
    pObject->Name.nSize = 0;
    pObject->pVTable = (const void*)g_000000014180A0A8;
    char* pBuffer = pObject->Name.pBuffer;
    pObject->Name.pData = pBuffer;
    pObject->Name.nCapacity = 0x800000000000000Full;
    pObject->Name.pData[0] = 0;
    sub_0000000140713320();
    ProtoString_1413B9650* pDefault = g_0000000141DEAF58;
    pObject->n30 = 0;
    _ReadWriteBarrier();
    pObject->p38 = pDefault;
    pObject->n40 = pDefault;
    return pObject;
}
