// Registers the "popcorn_uber_billboard_v" shader with the shader table and drops the handle it hands back.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_000000014006C220
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Shader_14006C220;

struct ShaderRef_14006C220
{
    Shader_14006C220* pShader;                 // 0x00
    RefCount_000000014006C220* pRefCount;      // 0x08

    ~ShaderRef_14006C220()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_000000014006C220* pCount = pRefCount;
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

struct ShaderTable_14006C220
{
    ShaderRef_14006C220 Register(unsigned char nKind, const char* pName);   // 0x000000014084A4C0
};

extern ShaderTable_14006C220 g_0000000141E4B218;   // 0x0000000141E4B218

// 0x000000014006C220
bool sub_000000014006C220()
{
    g_0000000141E4B218.Register(0, "popcorn_uber_billboard_v");
    return true;
}
