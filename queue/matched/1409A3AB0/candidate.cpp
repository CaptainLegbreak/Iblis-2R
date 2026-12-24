#include "D2R/Allocator.h"

struct Member_1409A3EB0;
void sub_00000001409A6AA0(Member_1409A3EB0* p);   // 0x00000001409A6AA0
struct Buffer_00000001409A3BF0;
void sub_00000001409A3BF0(Buffer_00000001409A3BF0* pThis);   // 0x00000001409A3BF0

struct HINSTANCE__;
struct Guid_1409A3AB0
{
    unsigned long long a[2];
};
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringW(const wchar_t* szText);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HINSTANCE__* hModule);

struct Unknown_1409A3AB0
{
    virtual long __stdcall QueryInterface(const Guid_1409A3AB0& tId, void** ppObject);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};
// IDXGIDebug1
struct DxgiDebug_1409A3AB0 : Unknown_1409A3AB0
{
    virtual long __stdcall ReportLiveObjects(Guid_1409A3AB0 tApi, int nFlags);
};
extern const Guid_1409A3AB0 g_00000001416764B8;   // 0x00000001416764B8
extern const Guid_1409A3AB0 g_0000000141676448;   // 0x0000000141676448

// The graphics device's libraries; in the end it lists the objects still alive.
struct Device_1409A3AB0
{
    char unk0x000[0x88];
    HINSTANCE__* hModule88;                 // 0x088
    char unk0x090[0x10];
    long (__stdcall* pfnGetDebugInterface)(unsigned int nFlags, const Guid_1409A3AB0& tId, void** ppDebug);   // 0x0A0
    char unk0x0a8[8];
    HINSTANCE__* hModuleB0;                 // 0x0B0
    char unk0x0b8[0x48];
    Unknown_1409A3AB0* pDevice;             // 0x100

    __forceinline void ReportLiveObjects()
    {
        DxgiDebug_1409A3AB0* pDebug;
        if (pfnGetDebugInterface && pfnGetDebugInterface(0, g_00000001416764B8, (void**)&pDebug) >= 0)
        {
            OutputDebugStringW(L"ReportLiveObjects:\n");
            pDebug->ReportLiveObjects(g_0000000141676448, 7);
            pDebug->Release();
        }
    }
    __forceinline void Shutdown()
    {
        sub_00000001409A6AA0((Member_1409A3EB0*)this);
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
    __forceinline ~Device_1409A3AB0()
    {
        Shutdown();
        sub_00000001409A3BF0((Buffer_00000001409A3BF0*)this);
    }
};

struct Table_1409AA230
{
    virtual ~Table_1409AA230();   // 0x00000001409AA230
    char unk0x008[0x290];
};
struct Object_1409A3AB0 : Table_1409AA230
{
    Device_1409A3AB0 tDevice;               // 0x298

    Object_1409A3AB0();
    ~Object_1409A3AB0() override {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1409A3AB0::Object_1409A3AB0() {}

// 0x00000001409A3AB0 thunk vdtor:Object_1409A3AB0
