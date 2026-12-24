// Registers the "popcorn_uber_billboard_p" shader with the shader table and drops the handle it hands back.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_000000014006C170
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Shader_14006C170;

struct ShaderRef_14006C170
{
    Shader_14006C170* pShader;                 // 0x00
    RefCount_000000014006C170* pRefCount;      // 0x08

    ~ShaderRef_14006C170()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_000000014006C170* pCount = pRefCount;
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

struct ShaderTable_14006BF60
{
    ShaderRef_14006C170 Register(unsigned char nKind, const char* pName);   // 0x000000014084A4C0
};

extern ShaderTable_14006BF60 g_0000000141E4B218;   // 0x0000000141E4B218

// 0x000000014006C170
bool sub_000000014006C170()
{
    g_0000000141E4B218.Register(6, "popcorn_uber_billboard_p");
    return true;
}
