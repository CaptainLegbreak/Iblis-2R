extern "C" unsigned long long __cdecl wcslen(const wchar_t*);
#pragma intrinsic(wcslen)
void sub_00000001407C3A90(void* pMemory, unsigned long long nSize);   // 0x00000001407C3A90
extern const char g_00000001417F86D0[];   // 0x00000001417F86D0

// A wide string whose capacity's top bit is set while the text is in its own buffer.
struct WideString_140A2CEF0
{
    wchar_t* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    wchar_t aBuffer[8];                     // 0x18

    WideString_140A2CEF0(const wchar_t* pText, unsigned long long nLength);
};
void sub_0000000140A2CBF0(WideString_140A2CEF0* pString, const wchar_t* pText, unsigned long long nLength);   // 0x0000000140A2CBF0
// iblis: differs the string has its own name and members in this unit; same layout and registers
inline WideString_140A2CEF0::WideString_140A2CEF0(const wchar_t* pText, unsigned long long nLength) { sub_0000000140A2CBF0(this, pText, nLength); }

struct String_140BC12B0
{
    union
    {
        char aBuffer[16];
        char* pPtr;
    };
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18

    String_140BC12B0(const char* pSource, unsigned long long nCount);   // 0x0000000140BC12B0
    const char* Data() const { return nCapacity >= 0x10 ? pPtr : aBuffer; }
    ~String_140BC12B0()
    {
        if (nCapacity >= 0x10)
            sub_00000001407C3A90(pPtr, nCapacity + 1);
    }
};

struct Deletable_14132E560
{
    virtual void Destroy(int bFree) = 0;
};

struct Holder_14132E560
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual Deletable_14132E560* Release() = 0;
};

struct Text_14132E560
{
    union
    {
        char* pData;
        char aBuffer[16];
    };
    unsigned long long nSize;
    unsigned long long nCapacity;
    const char* Data() const { return nCapacity >= 0x10 ? pData : aBuffer; }
    void Tidy()
    {
        if (nCapacity >= 0x10)
            sub_00000001407C3A90(pData, nCapacity + 1);
        nSize = 0;
        nCapacity = 0xF;
        aBuffer[0] = 0;
    }
};

struct WideText_14132E560
{
    union
    {
        wchar_t* pData;
        wchar_t aBuffer[8];
    };
    unsigned long long nSize;
    unsigned long long nCapacity;
    void Tidy()
    {
        if (nCapacity >= 8)
            sub_00000001407C3A90(pData, nCapacity * 2 + 2);
        nSize = 0;
        nCapacity = 7;
        aBuffer[0] = 0;
    }
};

// The converted text: the same wide string, freed when it goes.
struct Wide_14132C130 : WideText_14132E560
{
    const wchar_t* Data() const { return nCapacity >= 8 ? pData : aBuffer; }
    ~Wide_14132C130()
    {
        if (nCapacity >= 8)
            sub_00000001407C3A90(pData, nCapacity * 2 + 2);
    }
};

// A UTF-8 converter (std::wstring_convert-like, with a vtable).
struct Converter_14132E600
{
    const void* pVtable;                    // 0x00
    char unk0x08[0x10];
    Holder_14132E560* pHolder;              // 0x18
    Text_14132E560 tText;                   // 0x20
    WideText_14132E560 tWide;               // 0x40
    char unk0x60[0x20];

    Converter_14132E600();   // 0x000000014132E600
    Wide_14132C130 FromBytes(const char* pFirst, const char* pLast);   // 0x000000014132EB40
    ~Converter_14132E600()
    {
        pVtable = g_00000001417F86D0;
        tWide.Tidy();
        tText.Tidy();
        if (pHolder)
        {
            Deletable_14132E560* pItem = pHolder->Release();
            if (pItem)
                pItem->Destroy(1);
        }
    }
};

struct View_14132C130
{
    const char* pData;
    unsigned long long nSize;
};

// Converts UTF-8 text to wide.
// 0x000000014132C130
WideString_140A2CEF0 sub_000000014132C130(const View_14132C130& tText)
{
    String_140BC12B0 sBytes(tText.pData, tText.nSize);
    Converter_14132E600 tConverter;
    const char* pBytes = sBytes.Data();
    Wide_14132C130 sWide = tConverter.FromBytes(pBytes, pBytes + sBytes.nSize);
    const wchar_t* p = sWide.Data();
    return WideString_140A2CEF0(p, *p ? wcslen(p) : 0);
}
