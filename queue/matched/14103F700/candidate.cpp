struct Unk14103F700Value
{
    float fValue;                           // 0x00
    Unk14103F700Value();
};

typedef Unk14103F700Value (*Unk14103F700Getter)(void* pSource, void* pContext);

struct Unk14103F700
{
    void* pSource;                          // 0x00
    void* p08;                              // 0x08
    void* pContext;                         // 0x10
    void Get(void* pUnused, Unk14103F700Getter pfnGet, float* pOut);
};

// 0x000000014103F700
void Unk14103F700::Get(void* pUnused, Unk14103F700Getter pfnGet, float* pOut)
{
    Unk14103F700Value tValue = pfnGet(pSource, pContext);
    *pOut = tValue.fValue;
}
