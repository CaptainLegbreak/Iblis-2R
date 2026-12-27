#include <intrin.h>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern volatile long g_0000000141C1DD88;   // 0x0000000141C1DD88

inline long NextId_1409CE030()
{
    const long nOld = _InterlockedExchangeAdd(&g_0000000141C1DD88, 1);
    return nOld + 1;
}

struct IUnknown_1409CB600
{
    virtual long QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};
struct ID3D11ClassLinkage_1409CE030;

struct ID3D11Device_1409CE030
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual long CreateVertexShader(const void* pCode, unsigned long long nSize, ID3D11ClassLinkage_1409CE030* pLinkage, IUnknown_1409CB600** ppShader);   // 0x60
    virtual long CreateHullShader(const void* pCode, unsigned long long nSize, ID3D11ClassLinkage_1409CE030* pLinkage, IUnknown_1409CB600** ppShader);   // 0x68
    virtual void Slot14();
    virtual long CreateGeometryShader(const void* pCode, unsigned long long nSize, ID3D11ClassLinkage_1409CE030* pLinkage, IUnknown_1409CB600** ppShader);   // 0x78
    virtual long CreatePixelShader(const void* pCode, unsigned long long nSize, ID3D11ClassLinkage_1409CE030* pLinkage, IUnknown_1409CB600** ppShader);   // 0x80
    virtual long CreateDomainShader(const void* pCode, unsigned long long nSize, ID3D11ClassLinkage_1409CE030* pLinkage, IUnknown_1409CB600** ppShader);   // 0x88
    virtual long CreateComputeShader(const void* pCode, unsigned long long nSize, ID3D11ClassLinkage_1409CE030* pLinkage, IUnknown_1409CB600** ppShader);   // 0x90
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual long GetDeviceRemovedReason();   // 0x138
};

struct Error_1409D5910
{
    char nCode;                         // 0x00
    char nCategory;                     // 0x01
    long hResult;                       // 0x04

    Error_1409D5910() {}
    explicit Error_1409D5910(int n) : nCode((char)n), nCategory(0), hResult(0) {}
};

inline void SetError_1409D5910(Error_1409D5910* pError, long hResult)
{
    switch (hResult)
    {
    case 0:
        pError->nCode = 0;
        pError->nCategory = 4;
        pError->hResult = 0;
        break;
    case (long)0x8007000E:
        pError->nCode = 2;
        pError->nCategory = 4;
        pError->hResult = hResult;
        break;
    case (long)0x887A0001:
    case (long)0x887A0005:
    case (long)0x887A0006:
    case (long)0x887A0007:
    case (long)0x887A0020:
        pError->nCode = 3;
        pError->nCategory = 4;
        pError->hResult = hResult;
        break;
    default:
        pError->nCode = 1;
        pError->nCategory = 4;
        pError->hResult = hResult;
        break;
    }
}
inline Error_1409D5910 MakeError_1409D5910(long hResult)
{
    Error_1409D5910 tError;
    SetError_1409D5910(&tError, hResult);
    return tError;
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

// The memory behind a shader's code, held inline or on the heap; whoever holds it releases it
struct IShaderMemory_1409CE030
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Release();
};
struct ShaderMemory_1409CE030
{
    Tagged14005F1C0 tHeld;              // 0x00
    char aInline[0x20];                 // 0x08

    ShaderMemory_1409CE030() { tHeld.nValue = 1; }
    IShaderMemory_1409CE030* Get()
    {
        return tHeld.bHeap ? (IShaderMemory_1409CE030*)(tHeld.nValue & ~1ull) : (IShaderMemory_1409CE030*)this;
    }
    void Destroy()
    {
        IShaderMemory_1409CE030* pHeld = Get();
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tHeld);
        }
    }
    void Set(ShaderMemory_1409CE030& tOther)
    {
        Destroy();
        sub_000000014007FF80(&tHeld.nValue, &tOther.tHeld.nValue);
    }
    void Release()
    {
        if (Get())
            Get()->Release();
    }
    ~ShaderMemory_1409CE030() { Destroy(); }
};

// An offset from the field itself
struct RelativePtr_1409CE030
{
    int nOffset;                        // 0x00

    const void* Get() const { return (const char*)this + nOffset; }
};

// A compiled shader as the asset files hold it
struct ShaderBinary_1409CE030
{
    unsigned int nVersion;              // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
    char unk018[0x28 - 0x18];
    void* p28;                          // 0x28
    unsigned int nCodeSize;             // 0x30
    RelativePtr_1409CE030 tCode;              // 0x34
};
struct ShaderDesc_1409CE030
{
    unsigned char n00;                  // 0x00
    unsigned char nType;                // 0x01
    const ShaderBinary_1409CE030* pBinary;    // 0x08
};

struct Shader_1409CE030
{
    long nId = NextId_1409CE030();            // 0x00
    IUnknown_1409CB600* pShader = nullptr;   // 0x08
    void* p10 = nullptr;                // 0x10
    void* p18 = nullptr;                // 0x18
    void* p20 = nullptr;                // 0x20
    const void* pCode = nullptr;        // 0x28
    unsigned int nCodeSize = 0;         // 0x30
    ShaderMemory_1409CE030 tMemory;           // 0x38
};

struct Device_1409CE030
{
    char unk000[0x10];
    IAllocator_415AEB00* pAllocator;    // 0x010
    char unk018[0x58 - 0x18];
    ID3D11Device_1409CE030* pDevice;    // 0x058

    Error_1409D5910 MakeResult(long hResult)
    {
        if (hResult == (long)0x887A0005)
            hResult = pDevice->GetDeviceRemovedReason();
        return MakeError_1409D5910(hResult);
    }
    void DestroyShader(Shader_1409CE030* pShader)
    {
        if (pShader)
        {
            if (pShader->pCode)
                pShader->tMemory.Release();
            if (pShader->pShader)
            {
                pShader->pShader->Release();
                pShader->pShader = nullptr;
            }
            IAllocator_415AEB00* pFrom = pAllocator;
            pShader->~Shader_1409CE030();
            pFrom->Free(pShader);
        }
    }
    Error_1409D5910 CreateShader(const ShaderDesc_1409CE030* pDesc, Shader_1409CE030** ppShader, ShaderMemory_1409CE030& tMemory);
    Error_1409D5910 sub_00000001409A2A10(int nSeverity, const char* szFunction, Error_1409D5910 tError, const char* szFormat, ...);   // 0x00000001409A2A10
    // iblis: differs the device logs through it; the severity is an int (r8d = 2 at the call) and the value is an error code
};

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_1409CE030
{
    F tFunc;
    bool bActive;

    Guard_1409CE030(F f) : tFunc(f), bActive(true) {}
    __declspec(noinline) ~Guard_1409CE030()   // 0x00000001409D5DD0
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// pm_dx11::Device::CreateShader: the driver's shader for a compiled one. Vertex and hull shaders keep their code, which
// input layouts need, and the memory it lies in; for the rest that memory is released at the end.
// 0x00000001409CE030
Error_1409D5910 Device_1409CE030::CreateShader(const ShaderDesc_1409CE030* pDesc, Shader_1409CE030** ppShader, ShaderMemory_1409CE030& tMemory)
{
    const ShaderBinary_1409CE030* pBinary = pDesc->pBinary;
    if (pBinary->nVersion != 3)
        return sub_00000001409A2A10(2, "pm_dx11::Device::CreateShader", Error_1409D5910(1), "Invalid Shader Version: %u", pBinary->nVersion);
    Shader_1409CE030* pShader = new (pAllocator->Allocate(sizeof(Shader_1409CE030), 8)) Shader_1409CE030();
    auto tClean = [&tMemory, this, &pShader]
    {
        tMemory.Release();
        Device_1409CE030* pSelf = this;
        pSelf->DestroyShader(pShader);
    };
    Guard_1409CE030<decltype(tClean)> tGuard(tClean);
    pShader->p10 = pBinary->p08;
    pShader->p18 = pBinary->p10;
    pShader->p20 = pBinary->p28;
    const void* pCode = pBinary->tCode.Get();
    const unsigned int nCodeSize = pBinary->nCodeSize;
    long hResult;
    switch (pDesc->nType)
    {
    case 0:
        hResult = pDevice->CreateVertexShader(pCode, nCodeSize, nullptr, &pShader->pShader);
        pShader->tMemory.Set(tMemory);
        pShader->pCode = pCode;
        pShader->nCodeSize = nCodeSize;
        break;
    case 1:
        hResult = pDevice->CreatePixelShader(pCode, nCodeSize, nullptr, &pShader->pShader);
        break;
    case 2:
        hResult = pDevice->CreateDomainShader(pCode, nCodeSize, nullptr, &pShader->pShader);
        break;
    case 3:
        hResult = pDevice->CreateHullShader(pCode, nCodeSize, nullptr, &pShader->pShader);
        pShader->tMemory.Set(tMemory);
        pShader->pCode = pCode;
        pShader->nCodeSize = nCodeSize;
        break;
    case 6:
        hResult = pDevice->CreateGeometryShader(pCode, nCodeSize, nullptr, &pShader->pShader);
        break;
    case 7:
        hResult = pDevice->CreateComputeShader(pCode, nCodeSize, nullptr, &pShader->pShader);
        break;
    default:
        return sub_00000001409A2A10(2, "pm_dx11::Device::CreateShader", Error_1409D5910(1), "CreateShader Failed: Invalid shader type %d", pDesc->nType);
    }
    if (hResult < 0)
        return sub_00000001409A2A10(2, "pm_dx11::Device::CreateShader", MakeResult(hResult), "CreateShader Failed");
    if (pDesc->nType != 0)
        tMemory.Release();
    *ppShader = pShader;
    tGuard.Dismiss();
    return Error_1409D5910(0);
}
