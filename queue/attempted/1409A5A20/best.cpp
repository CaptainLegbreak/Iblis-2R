// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Vector_1404B9CE0
{
    unsigned short* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;          //      set: pData is storage the vector does not own

    Vector_1404B9CE0() : pData(nullptr), nSize(0), nCapacity(0), bFixed(0) {}
    ~Vector_1404B9CE0()
    {
        if (!bFixed)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    void PushBack(const unsigned short& nValue);   // 0x00000001404B9CE0
};

struct HWND__;
struct Device_1409A84E0;

// DXGI_OUTPUT_DESC1 (dxgi1_6.h)
struct DXGI_OUTPUT_DESC1_1409A5A20
{
    wchar_t DeviceName[32];                 // 0x00
    long DesktopCoordinates[4];             // 0x40
    int AttachedToDesktop;                  // 0x50
    int Rotation;                           // 0x54
    void* Monitor;                          // 0x58
    unsigned int BitsPerColor;              // 0x60
    int ColorSpace;                         // 0x64 (DXGI_COLOR_SPACE_TYPE)
    float RedPrimary[2];                    // 0x68
    float GreenPrimary[2];                  // 0x70
    float BluePrimary[2];                   // 0x78
    float WhitePoint[2];                    // 0x80
    float MinLuminance;                     // 0x88
    float MaxLuminance;                     // 0x8C
    float MaxFullFrameLuminance;            // 0x90
};

struct IDXGIOutput
{
    virtual long __stdcall QueryInterface(const void* riid, void** ppObject);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};
struct IDXGIOutput6_1409A5A20
{
    virtual long __stdcall QueryInterface(const void* riid, void** ppObject);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual void Slot03(); virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11(); virtual void Slot12();
    virtual void Slot13(); virtual void Slot14(); virtual void Slot15(); virtual void Slot16(); virtual void Slot17();
    virtual void Slot18(); virtual void Slot19(); virtual void Slot20(); virtual void Slot21(); virtual void Slot22();
    virtual void Slot23(); virtual void Slot24(); virtual void Slot25(); virtual void Slot26();
    virtual long __stdcall GetDesc1(DXGI_OUTPUT_DESC1_1409A5A20* pDesc);   // 0xD8
};

IDXGIOutput* sub_00000001409A84E0(Device_1409A84E0* pThis, HWND__* hWnd);   // 0x00000001409A84E0
extern const char g_0000000141676458[];   // 0x0000000141676458

// A swap-chain format and the colour space it is presented in, one byte each
struct SwapFormat_1409A5A20
{
    unsigned char nFormat;                  // 0x00
    unsigned char nColorSpace;              // 0x01
};

static inline void Push(Vector_1404B9CE0& rFormats, SwapFormat_1409A5A20& rFormat, unsigned char nFormat, unsigned char nColorSpace)
{
    rFormat.nFormat = nFormat;
    rFormat.nColorSpace = nColorSpace;
    rFormats.PushBack(reinterpret_cast<const unsigned short&>(rFormat));
}

template <class T>
static inline const T& Min_1409A5A20(const T& a, const T& b)
{
    return a < b ? a : b;
}

struct Result_1409A5A20
{
    bool bTruncated;                        // 0x00
    unsigned char nKind;                    // 0x01
    int nValue;                             // 0x04

    Result_1409A5A20(bool b) : bTruncated(b), nKind(0), nValue(0) {}
};

struct Device_1409A5A20
{
    Result_1409A5A20 GetFormats(int nFeatureLevel, HWND__* hWnd, unsigned int* pnCount, unsigned short* pFormats);
};

// Lists the swap-chain formats this device can present to the window: four always, two more from feature level
// 0xA000, and the HDR ones when the window's output is in an HDR10 (12) or scRGB (1) colour space. Copies up to
// *pnCount of them and says whether the list was cut.
// 0x00000001409A5A20
Result_1409A5A20 Device_1409A5A20::GetFormats(int nFeatureLevel, HWND__* hWnd, unsigned int* pnCount, unsigned short* pFormats)
{
    Vector_1404B9CE0 tFormats;
    SwapFormat_1409A5A20 tFormat;
    Push(tFormats, tFormat, 0x1F, 0);
    Push(tFormats, tFormat, 0x20, 0);
    Push(tFormats, tFormat, 0x24, 0);
    Push(tFormats, tFormat, 0x25, 0);
    if (nFeatureLevel >= 0xA000)
    {
        Push(tFormats, tFormat, 0x32, 1);
        Push(tFormats, tFormat, 0x26, 0);
    }
    if (IDXGIOutput* pOutput = sub_00000001409A84E0((Device_1409A84E0*)this, hWnd))
    {
        IDXGIOutput6_1409A5A20* pOutput6;
        if (pOutput->QueryInterface(g_0000000141676458, (void**)&pOutput6) >= 0)
        {
            DXGI_OUTPUT_DESC1_1409A5A20 tDesc;
            if (pOutput6->GetDesc1(&tDesc) >= 0)
            {
                if (tDesc.ColorSpace == 12)
                {
                    Push(tFormats, tFormat, 0x32, 2);
                    Push(tFormats, tFormat, 0x26, 4);
                }
                if (tDesc.ColorSpace == 1)
                {
                    Push(tFormats, tFormat, 0x32, 2);
                }
            }
            pOutput6->Release();
        }
        pOutput->Release();
    }

    bool bTruncated;
    if (pFormats)
    {
        const unsigned int nSize = (unsigned int)tFormats.nSize;
        const bool bAll = *pnCount >= nSize;
        *pnCount = Min_1409A5A20(*pnCount, nSize);
        for (unsigned int i = 0; i < *pnCount; ++i)
            pFormats[i] = tFormats.pData[i];
        bTruncated = !bAll;
    }
    else
    {
        *pnCount = (unsigned int)tFormats.nSize;
        bTruncated = false;
    }
    return Result_1409A5A20(bTruncated);
}
