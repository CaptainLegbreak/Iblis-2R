struct Result_140AAFA20
{
    int nValue;

    Result_140AAFA20(int nNewValue) : nValue(nNewValue) {}
};

extern void* g_0000000141CFBE88;   // 0x0000000141CFBE88
struct Files_140AFB8B0
{
    unsigned char sub_0000000140AFB8B0(unsigned long long nId, unsigned int* pTransferred);   // 0x0000000140AFB8B0
};

struct Query_140AAFA20
{
    Result_140AAFA20 Find(void** ppKey);
};

// 0x0000000140AAFA20
Result_140AAFA20 Query_140AAFA20::Find(void** ppKey)
{
    int nExtra = 0;
    return Result_140AAFA20(((Files_140AFB8B0*)g_0000000141CFBE88)->sub_0000000140AFB8B0((unsigned long long)(*ppKey), (unsigned int*)&nExtra) ? 2 : 1);
}
