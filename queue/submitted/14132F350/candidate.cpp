// Releases the three COM interfaces, uninitializes COM when this object initialized it, then destroys the members.
extern "C" __declspec(dllimport) void __stdcall CoUninitialize();

struct IUnknown
{
    virtual long __stdcall QueryInterface(const void* riid, void** ppvObject) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

// WRL's ComPtr: Reset releases and clears, the destructor releases.
struct ComPtr
{
    IUnknown* ptr_;

    ~ComPtr()
    {
        if (ptr_)
            ptr_->Release();
    }

    void Reset()
    {
        IUnknown* temp = ptr_;
        if (temp)
        {
            ptr_ = 0;
            temp->Release();
        }
    }
};

struct Object_14132F350
{
    char unk0x00[0x10];                     // 0x00
    bool bComInitialized;                   // 0x10
    ComPtr tFirst;                          // 0x18
    ComPtr tSecond;                         // 0x20
    ComPtr tThird;                          // 0x28
    ~Object_14132F350();
};

// 0x000000014132F350
Object_14132F350::~Object_14132F350()
{
    tThird.Reset();
    tSecond.Reset();
    tFirst.Reset();
    if (bComInitialized)
        CoUninitialize();
}
