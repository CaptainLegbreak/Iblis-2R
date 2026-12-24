extern "C" unsigned long long __cdecl wcslen(const wchar_t*);
#pragma intrinsic(wcslen)
void sub_0000000140752EC0(void* pMemory, unsigned long long nSize);   // 0x0000000140752EC0
extern const char g_000000014170B088[];   // 0x000000014170B088

// A wide string whose capacity's top bit is set while the text is in its own buffer.
struct WideString_1409BA2E0
{
    wchar_t* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    wchar_t aBuffer[8];                     // 0x18

    WideString_1409BA2E0(const wchar_t* pText, unsigned long long nLength);
};
void sub_00000001409B9FE0(WideString_1409BA2E0* pString, const wchar_t* pText, unsigned long long nLength);   // 0x00000001409B9FE0
// iblis: differs the string has its own name and members in this unit; same layout and registers
inline WideString_1409BA2E0::WideString_1409BA2E0(const wchar_t* pText, unsigned long long nLength) { sub_00000001409B9FE0(this, pText, nLength); }

struct String_140B46F70
{
    union
    {
        char aBuffer[16];
        char* pPtr;
    };
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18

    String_140B46F70(const char* pSource, unsigned long long nCount);   // 0x0000000140B46F70
    const char* Data() const { return nCapacity >= 0x10 ? pPtr : aBuffer; }
    ~String_140B46F70()
    {
        if (nCapacity >= 0x10)
            sub_0000000140752EC0(pPtr, nCapacity + 1);
    }
};

struct Deletable_1412A7FB0
{
    virtual void Destroy(int bFree) = 0;
};

struct Holder_1412A7FB0
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual Deletable_1412A7FB0* Release() = 0;
};

struct Text_1412A7FB0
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
            sub_0000000140752EC0(pData, nCapacity + 1);
        nSize = 0;
        nCapacity = 0xF;
        aBuffer[0] = 0;
    }
};

struct WideText_1412A7FB0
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
            sub_0000000140752EC0(pData, nCapacity * 2 + 2);
        nSize = 0;
        nCapacity = 7;
        aBuffer[0] = 0;
    }
};

// The converted text: the same wide string, freed when it goes.
struct Wide_1412A5B80 : WideText_1412A7FB0
{
    const wchar_t* Data() const { return nCapacity >= 8 ? pData : aBuffer; }
    ~Wide_1412A5B80()
    {
        if (nCapacity >= 8)
            sub_0000000140752EC0(pData, nCapacity * 2 + 2);
    }
};

// A UTF-8 converter (std::wstring_convert-like, with a vtable).
struct Converter_1412A8050
{
    const void* pVtable;                    // 0x00
    char unk0x08[0x10];
    Holder_1412A7FB0* pHolder;              // 0x18
    Text_1412A7FB0 tText;                   // 0x20
    WideText_1412A7FB0 tWide;               // 0x40
    char unk0x60[0x20];

    Converter_1412A8050();   // 0x00000001412A8050
    Wide_1412A5B80 FromBytes(const char* pFirst, const char* pLast);   // 0x00000001412A8590
    ~Converter_1412A8050()
    {
        pVtable = g_000000014170B088;
        tWide.Tidy();
        tText.Tidy();
        if (pHolder)
        {
            Deletable_1412A7FB0* pItem = pHolder->Release();
            if (pItem)
                pItem->Destroy(1);
        }
    }
};

struct View_1412A5B80
{
    const char* pData;
    unsigned long long nSize;
};

// Converts UTF-8 text to wide.
// 0x00000001412A5B80
WideString_1409BA2E0 sub_00000001412A5B80(const View_1412A5B80& tText)
{
    String_140B46F70 sBytes(tText.pData, tText.nSize);
    Converter_1412A8050 tConverter;
    const char* pBytes = sBytes.Data();
    Wide_1412A5B80 sWide = tConverter.FromBytes(pBytes, pBytes + sBytes.nSize);
    const wchar_t* p = sWide.Data();
    return WideString_1409BA2E0(p, *p ? wcslen(p) : 0);
}
