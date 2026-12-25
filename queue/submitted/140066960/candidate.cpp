extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_140066960
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct SharedPtr_140066960
{
    void* pObject;                          // 0x00
    RefCount_140066960* pRefCount;          // 0x08
};

struct ShaderTable_14006BF60;
extern ShaderTable_14006BF60 g_0000000141D5BF68;   // 0x0000000141D5BF68
void sub_00000001407D9380(ShaderTable_14006BF60* pTable, SharedPtr_140066960* pResult, unsigned char nStage, const char* szName);   // 0x00000001407D9380

// Loads one of the particle library's shaders once and drops the reference again.
// 0x0000000140066960
bool sub_0000000140066960()
{
    SharedPtr_140066960 tShader;
    sub_00000001407D9380(&g_0000000141D5BF68, &tShader, 0, "popcorn_default_v");
    if (tShader.pRefCount && _InterlockedExchangeAdd(&tShader.pRefCount->nUses, -1) == 1)
    {
        RefCount_140066960* pRefCount = tShader.pRefCount;
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            tShader.pRefCount->DeleteThis();
    }
    return true;
}
