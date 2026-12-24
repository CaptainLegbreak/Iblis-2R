struct Root_140A62BD0
{
    char _pad000[0x5D8];
    void* pDefault;                 // 0x5D8
};

extern Root_140A62BD0* g_0000000141CFBE70;   // 0x0000000141CFBE70

void sub_0000000140A63FF0(int* pError);   // 0x0000000140A63FF0

struct Holder_140A62BD0
{
    char _pad00[0x08];
    void* pValue;                   // 0x08
};

// 0x0000000140A62BD0
void* sub_0000000140A62BD0(Holder_140A62BD0* pHolder, int* pError)
{
    if (*pError > 0)
    {
        return nullptr;
    }
    *pError = 0;
    void* pValue = pHolder->pValue;
    if (pValue == nullptr)
    {
        sub_0000000140A63FF0(pError);
        pValue = g_0000000141CFBE70->pDefault;
    }
    return pValue;
}
