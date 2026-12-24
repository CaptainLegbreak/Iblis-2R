extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)
void sub_0000000140752EC0(void* pMemory, unsigned long long nSize);   // 0x0000000140752EC0
extern const char g_000000014170B088[];   // 0x000000014170B088

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_1400357E0(const char* pText, unsigned long long nLength);
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
inline String_1400357E0::String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }

struct WString_1412DEB30
{
    union
    {
        wchar_t aBuffer[8];
        wchar_t* pPtr;
    };
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18

    WString_1412DEB30(const wchar_t* pSource, unsigned long long nCount);   // 0x00000001412DEB30
    const wchar_t* Data() const { return nCapacity >= 8 ? pPtr : aBuffer; }
    ~WString_1412DEB30()
    {
        if (nCapacity >= 8)
            sub_0000000140752EC0(pPtr, nCapacity * 2 + 2);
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

// The converted bytes: the same string, freed when it goes.
struct Bytes_14130AA80 : Text_1412A7FB0
{
    ~Bytes_14130AA80()
    {
        if (nCapacity >= 0x10)
            sub_0000000140752EC0(pData, nCapacity + 1);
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
    Bytes_14130AA80 ToBytes(const wchar_t* pFirst, const wchar_t* pLast);   // 0x00000001412DEC30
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

struct WView_14130AA80
{
    const wchar_t* pData;
    unsigned long long nSize;
};

// Converts wide text to UTF-8.
// 0x000000014130AA80
String_1400357E0 sub_000000014130AA80(const WView_14130AA80& tText)
{
    WString_1412DEB30 sWide(tText.pData, tText.nSize);
    Converter_1412A8050 tConverter;
    const wchar_t* pWide = sWide.Data();
    Bytes_14130AA80 sBytes = tConverter.ToBytes(pWide, pWide + sWide.nSize);
    const char* p = sBytes.Data();
    return String_1400357E0(p, *p ? strlen(p) : 0);
}
