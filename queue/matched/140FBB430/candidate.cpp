struct Unk140FBB430Value
{
    float fValue;                           // 0x00
    Unk140FBB430Value();
};

typedef Unk140FBB430Value (*Unk140FBB430Getter)(void* pSource, void* pContext);

struct Unk140FBB430
{
    void* pSource;                          // 0x00
    void* p08;                              // 0x08
    void* pContext;                         // 0x10
    void Get(void* pUnused, Unk140FBB430Getter pfnGet, float* pOut);
};

// 0x0000000140FBB430
void Unk140FBB430::Get(void* pUnused, Unk140FBB430Getter pfnGet, float* pOut)
{
    Unk140FBB430Value tValue = pfnGet(pSource, pContext);
    *pOut = tValue.fValue;
}
