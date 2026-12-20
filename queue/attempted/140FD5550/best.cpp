inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

extern int g_0000000141D38140;   // 0x0000000141D38140
extern void* g_0000000141E0E940[0x80];   // 0x0000000141E0E940

struct ShaderInput_140FD5550
{
    unsigned int nId;                   // 0x00
    char pad04[0x08];
    unsigned int nFlags;                // 0x0C
    char pad10[0x04];
};

struct ShaderInputList_140FD5550
{
    ShaderInput_140FD5550* pInputs;     // 0x00
    unsigned int nCount;                // 0x08
};

class Shader_140FD5550
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void GetInputs(ShaderInputList_140FD5550* pList);
};

struct Binding_140FD5550
{
    void* pResource;                    // 0x00
    unsigned int nFlags;                // 0x08

    Binding_140FD5550() : pResource(nullptr), nFlags(0) {}
};

struct Array_140816520
{
    Binding_140FD5550* pData;           // 0x00
    unsigned int nCount;                // 0x08
    unsigned int nCapacity;             // 0x0C
};

bool sub_0000000140816520(Array_140816520* pArray, unsigned int nCount);   // 0x0000000140816520

inline bool ARRAY_Resize(Array_140816520* pArray, unsigned int nNewCount)
{
    unsigned int nSize = pArray->nCount;
    if (nNewCount > nSize)
    {
        if (pArray->nCapacity == 0)
        {
            if (!sub_0000000140816520(pArray, nNewCount))
                return false;
        }
        else if (nNewCount > pArray->nCapacity)
        {
            unsigned int nNew = nNewCount == 0 ? 8 : nNewCount + 8 + nNewCount / 2;
            if (nNew < nNewCount)
                return false;
            if (!sub_0000000140816520(pArray, nNew))
                return false;
        }
        Binding_140FD5550* pEnd = pArray->pData + nNewCount;
        for (int i = (int)(nSize - nNewCount); i < 0; ++i)
            new (&pEnd[i]) Binding_140FD5550();
    }
    pArray->nCount = nNewCount;
    return true;
}

inline unsigned int FindInput(const ShaderInputList_140FD5550* pList, unsigned int nId)
{
    const ShaderInput_140FD5550* pInput = pList->pInputs;
    for (unsigned int i = 0; i < pList->nCount; ++i, ++pInput)
    {
        if (pInput->nId == nId)
            return i;
    }
    return g_0000000141D38140;
}

struct Buffer_140FD5550
{
    char pad00[0x08];
    char tData[0x28];                   // 0x08
};

template <typename T>
struct ArrayView_140FD5550
{
    T* pData;
    unsigned int nCount;

    T* begin() const { return pData; }
    T* end() const { return pData + nCount; }
};

struct Resources_140FD5550
{
    ArrayView_140FD5550<char*> tTextures;           // 0x00
    ArrayView_140FD5550<Buffer_140FD5550> tBuffers; // 0x10
};

struct TextureInfo_140FD5550
{
    unsigned int nId;                   // 0x00
    char pad04[0xC4];
};

struct SamplerInfo_140FD5550
{
    unsigned int nId;                   // 0x00
    char pad04[0x1C];
};

struct BufferInfo_140FD5550
{
    unsigned int nId;                   // 0x00
    char pad04[0x2C];
};

struct Layout_140FD5550
{
    char pad00[0x20];
    SamplerInfo_140FD5550* pSamplers;   // 0x20
    unsigned int nSamplers;             // 0x28
    char pad2C[0x24];
    TextureInfo_140FD5550* pTextures;   // 0x50
    unsigned int nTextures;             // 0x58
    char pad5C[0x04];
    BufferInfo_140FD5550* pBuffers;     // 0x60
    unsigned int nBuffers;              // 0x68
};

struct Program_140FD5550
{
    char pad00[0x38];
    Shader_140FD5550* pShader;          // 0x38
    Array_140816520 tBindings;          // 0x40
};

// 0x0000000140FD5550
void sub_0000000140FD5550(Program_140FD5550* pThis, Resources_140FD5550* pResources, const Layout_140FD5550* pLayout)
{
    ShaderInputList_140FD5550 tInputs;
    pThis->pShader->GetInputs(&tInputs);

    Array_140816520* pBindings = &pThis->tBindings;
    pThis->tBindings.nCount = 0;
    if (!ARRAY_Resize(pBindings, tInputs.nCount))
        return;

    for (unsigned int i = 0; i < tInputs.nCount; ++i)
    {
        Binding_140FD5550* pBinding = &pBindings->pData[i];
        const ShaderInput_140FD5550* pInput = &tInputs.pInputs[i];
        pBinding->nFlags &= 0x3FFFFFFF;
        unsigned int nInputFlags = pInput->nFlags;
        pBinding->nFlags |= (((unsigned char)~(nInputFlags >> 1) << 1) | ((unsigned char)~nInputFlags & 1)) << 30;
    }

    Binding_140FD5550* pData = pBindings->pData;
    unsigned int nTextures = pResources->tTextures.nCount;
    if (pLayout->nTextures == nTextures)
    {
        char** ppTextures = pResources->tTextures.pData;
        for (unsigned int i = 0; i < nTextures; ++i)
        {
            char* pTexture = ppTextures[i];
            if (pTexture)
            {
                unsigned int nId = pLayout->pTextures[i].nId;
                if (nId)
                {
                    unsigned int nIndex = FindInput(&tInputs, nId);
                    if (nIndex != g_0000000141D38140)
                    {
                        pData[nIndex].nFlags &= 0xC0000000;
                        pData[nIndex].pResource = pTexture + 0x10;
                    }
                }
            }
        }
    }

    pData = pBindings->pData;
    unsigned int nSamplers = pLayout->nSamplers;
    if (nSamplers > 0x80)
        nSamplers = 0x80;
    for (unsigned int i = 0; i < nSamplers; ++i)
    {
        unsigned int nId = pLayout->pSamplers[i].nId;
        if (!nId)
            continue;
        unsigned int nIndex = FindInput(&tInputs, nId);
        if (nIndex == g_0000000141D38140)
            continue;
        pData[nIndex].nFlags &= 0xC0000000;
        pData[nIndex].pResource = &g_0000000141E0E940[i];
    }

    pData = pBindings->pData;
    unsigned int nBuffers = pResources->tBuffers.nCount;
    if (pLayout->nBuffers == nBuffers)
    {
        Buffer_140FD5550* pBuffers = pResources->tBuffers.pData;
        for (unsigned int i = 0; i < nBuffers; ++i)
        {
            Buffer_140FD5550& tBuffer = pBuffers[i];
            if (*(void**)&tBuffer)
            {
                unsigned int nId = pLayout->pBuffers[i].nId;
                if (nId)
                {
                    unsigned int nIndex = FindInput(&tInputs, nId);
                    if (nIndex != g_0000000141D38140)
                    {
                        pData[nIndex].nFlags &= 0xC0000000;
                        pData[nIndex].pResource = tBuffer.tData;
                    }
                }
            }
        }
    }
}
