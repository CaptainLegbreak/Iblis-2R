#include "D2R/Allocator.h"

struct Member_140A16AC0;
void sub_0000000140A196B0(Member_140A16AC0* p);   // 0x0000000140A196B0
struct Buffer_0000000140A16800;
void sub_0000000140A16800(Buffer_0000000140A16800* pThis);   // 0x0000000140A16800

struct HINSTANCE__;
struct Guid_140A166C0
{
    unsigned long long a[2];
};
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringW(const wchar_t* szText);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HINSTANCE__* hModule);

struct Unknown_140A166C0
{
    virtual long __stdcall QueryInterface(const Guid_140A166C0& tId, void** ppObject);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};
// IDXGIDebug1
struct DxgiDebug_140A166C0 : Unknown_140A166C0
{
    virtual long __stdcall ReportLiveObjects(Guid_140A166C0 tApi, int nFlags);
};
extern const Guid_140A166C0 g_0000000141763738;   // 0x0000000141763738
extern const Guid_140A166C0 g_00000001417635F0;   // 0x00000001417635F0

// The graphics device's libraries; in the end it lists the objects still alive.
struct Device_140A166C0
{
    char unk0x000[0x88];
    HINSTANCE__* hModule88;                 // 0x088
    char unk0x090[0x10];
    long (__stdcall* pfnGetDebugInterface)(unsigned int nFlags, const Guid_140A166C0& tId, void** ppDebug);   // 0x0A0
    char unk0x0a8[8];
    HINSTANCE__* hModuleB0;                 // 0x0B0
    char unk0x0b8[0x48];
    Unknown_140A166C0* pDevice;             // 0x100

    __forceinline void ReportLiveObjects()
    {
        DxgiDebug_140A166C0* pDebug;
        if (pfnGetDebugInterface && pfnGetDebugInterface(0, g_0000000141763738, (void**)&pDebug) >= 0)
        {
            OutputDebugStringW(L"ReportLiveObjects:\n");
            pDebug->ReportLiveObjects(g_00000001417635F0, 7);
            pDebug->Release();
        }
    }
    __forceinline void Shutdown()
    {
        sub_0000000140A196B0((Member_140A16AC0*)this);
        if (pDevice)
        {
            pDevice->Release();
            pDevice = nullptr;
        }
        ReportLiveObjects();
        if (hModuleB0)
        {
            FreeLibrary(hModuleB0);
            hModuleB0 = nullptr;
        }
        if (hModule88)
        {
            FreeLibrary(hModule88);
            hModule88 = nullptr;
        }
    }
    __forceinline ~Device_140A166C0()
    {
        Shutdown();
        sub_0000000140A16800((Buffer_0000000140A16800*)this);
    }
};

struct Table_140A1CE40
{
    virtual ~Table_140A1CE40();   // 0x0000000140A1CE40
    char unk0x008[0x290];
};
struct Object_140A166C0 : Table_140A1CE40
{
    Device_140A166C0 tDevice;               // 0x298

    Object_140A166C0();
    ~Object_140A166C0() override {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140A166C0::Object_140A166C0() {}

// 0x0000000140A166C0 thunk vdtor:Object_140A166C0
