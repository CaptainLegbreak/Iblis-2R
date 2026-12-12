struct Unk14103F800Value
{
    float fValue;                           // 0x00
    Unk14103F800Value();
};

typedef Unk14103F800Value (*Unk14103F800Getter)(void* pSource);

struct Unk14103F800
{
    void* pSource;
    void Get(void* pUnused, Unk14103F800Getter pfnGet, float* pOut);
};

// 0x000000014103F800
void Unk14103F800::Get(void* pUnused, Unk14103F800Getter pfnGet, float* pOut)
{
    Unk14103F800Value tValue = pfnGet(pSource);
    *pOut = tValue.fValue;
}
