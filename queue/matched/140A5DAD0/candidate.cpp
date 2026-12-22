// How a window changed since it was last seen: 2 when its client area is no longer the stored one. Without a device of its
// own the question goes to the shared one.
extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

struct HWND__;
struct tagRECT
{
    long left;
    long top;
    long right;
    long bottom;
};
extern "C" __declspec(dllimport) int __stdcall GetClientRect(HWND__* hWnd, tagRECT* lpRect);

struct Surface_140A5DAD0;
struct Window_140A5DAD0
{
    char aUnknown00[0x08];
    char tSurface[0x08];                    // 0x08
    HWND__* hWnd;                           // 0x10
    char aUnknown18[0x48 - 0x18];
    tagRECT tClient;                        // 0x48
};

struct Device_140A5DAD0;
unsigned char sub_0000000140A18970(Device_140A5DAD0* pDevice, Surface_140A5DAD0* pSurface);   // 0x0000000140A18970
// iblis: differs this unit's own view of the types; same registers and sizes

struct Shared_140A5DAD0
{
    char aUnknown00[0x20];
    Device_140A5DAD0* pDevice;              // 0x20
};

struct Presenter_140A5DAD0
{
    char aUnknown00[0x30];
    Shared_140A5DAD0* pShared;              // 0x30
    char aUnknown38[0x70 - 0x38];
    void* pOwnDevice;                       // 0x70
};

// 0x0000000140A5DAD0
unsigned char sub_0000000140A5DAD0(Presenter_140A5DAD0* pPresenter, Window_140A5DAD0* pWindow)
{
    if (pPresenter->pOwnDevice)
    {
        tagRECT tNow;
        GetClientRect(pWindow->hWnd, &tNow);
        return memcmp(&pWindow->tClient, &tNow, sizeof(tNow)) ? 2 : 0;
    }
    return sub_0000000140A18970(pPresenter->pShared->pDevice, reinterpret_cast<Surface_140A5DAD0*>(pWindow->tSurface));
}
