extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)
void sub_00000001407C3A90(void* pMemory, unsigned long long nSize);   // 0x00000001407C3A90
extern const char g_00000001417F86D0[];   // 0x00000001417F86D0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_140035890(const char* pText, unsigned long long nLength);
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
inline String_140035890::String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }

struct WString_14136D6A0
{
    union
    {
        wchar_t aBuffer[8];
        wchar_t* pPtr;
    };
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18

    WString_14136D6A0(const wchar_t* pSource, unsigned long long nCount);   // 0x000000014136D6A0
    const wchar_t* Data() const { return nCapacity >= 8 ? pPtr : aBuffer; }
    ~WString_14136D6A0()
    {
        if (nCapacity >= 8)
            sub_00000001407C3A90(pPtr, nCapacity * 2 + 2);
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

// The converted bytes: the same string, freed when it goes.
struct Bytes_1413998E0 : Text_14132E560
{
    ~Bytes_1413998E0()
    {
        if (nCapacity >= 0x10)
            sub_00000001407C3A90(pData, nCapacity + 1);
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
    Bytes_1413998E0 ToBytes(const wchar_t* pFirst, const wchar_t* pLast);   // 0x000000014136D7A0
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

struct WView_1413998E0
{
    const wchar_t* pData;
    unsigned long long nSize;
};

// Converts wide text to UTF-8.
// 0x00000001413998E0
String_140035890 sub_00000001413998E0(const WView_1413998E0& tText)
{
    WString_14136D6A0 sWide(tText.pData, tText.nSize);
    Converter_14132E600 tConverter;
    const wchar_t* pWide = sWide.Data();
    Bytes_1413998E0 sBytes = tConverter.ToBytes(pWide, pWide + sWide.nSize);
    const char* p = sBytes.Data();
    return String_140035890(p, *p ? strlen(p) : 0);
}
