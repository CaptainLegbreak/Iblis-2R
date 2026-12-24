struct Unk140FBB530Value
{
    float fValue;                           // 0x00
    Unk140FBB530Value();
};

typedef Unk140FBB530Value (*Unk140FBB530Getter)(void* pSource);

struct Unk140FBB530
{
    void* pSource;
    void Get(void* pUnused, Unk140FBB530Getter pfnGet, float* pOut);
};

// 0x0000000140FBB530
void Unk140FBB530::Get(void* pUnused, Unk140FBB530Getter pfnGet, float* pOut)
{
    Unk140FBB530Value tValue = pfnGet(pSource);
    *pOut = tValue.fValue;
}
