extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130

// A string with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct String_140069D50
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x9B];             // 0x18

    String_140069D50(const char* pText);   // 0x0000000140069D50
    ~String_140069D50()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
    void Append(const char* pText)
    {
        sub_000000014005F130((String_140035890*)this, (const char*)((void*)pText), *pText ? strlen(pText) : 0);
    }
};

void sub_00000001407C3320(const void* pArg);   // 0x00000001407C3320
// The tree declares the file check as void; this caller uses the answer it passes back.
inline bool FileExists_1406993F0(const char* pPath)
{
    using Fn = bool (*)(const void*);
    return reinterpret_cast<Fn>(sub_00000001407C3320)(pPath);
}

struct UI {char unknown00[0xB8];bool pending,bEnabled;};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590; // 0x0000000141EDE590
inline bool SpriteMode_14066BB00() {if(g_0000000141EF6910)return g_0000000141EF6910->bEnabled;return g_0000000141EDE590>0.0f;}

struct Layout_1406993F0
{
    const char* pName;              // 0x00
};

// Whether the layout's file exists (data/global/ui/Layouts/<name>.json, or <name>HD.json in sprite mode).
// 0x00000001406993F0
bool sub_00000001406993F0(const Layout_1406993F0* pLayout)
{
    const char* pName = pLayout->pName;
    String_140069D50 tPath("data/global/ui/Layouts/");
    tPath.Append(pName);
    tPath.Append(SpriteMode_14066BB00() ? "HD.json" : ".json");
    return FileExists_1406993F0(tPath.pData);
}
