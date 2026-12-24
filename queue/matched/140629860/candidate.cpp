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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
struct String_1400357E0
{
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};

// A string with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct String_140064800
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x9B];             // 0x18

    String_140064800(const char* pText);   // 0x0000000140064800
    ~String_140064800()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    void Append(const char* pText)
    {
        ((String_1400357E0*)this)->append((const char*)((void*)pText), *pText ? strlen(pText) : 0);
    }
};

void sub_0000000140752750(const void* pArg);   // 0x0000000140752750
// The tree declares the file check as void; this caller uses the answer it passes back.
inline bool FileExists_140629860(const char* pPath)
{
    using Fn = bool (*)(const void*);
    return reinterpret_cast<Fn>(sub_0000000140752750)(pPath);
}

struct UI {char unknown00[0xB8];bool pending,bEnabled;};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328; // 0x0000000141DEF328
inline bool SpriteMode_1405FC1C0() {if(g_0000000141E076A8)return g_0000000141E076A8->bEnabled;return g_0000000141DEF328>0.0f;}

struct Layout_140629860
{
    const char* pName;              // 0x00
};

// Whether the layout's file exists (data/global/ui/Layouts/<name>.json, or <name>HD.json in sprite mode).
// 0x0000000140629860
bool sub_0000000140629860(const Layout_140629860* pLayout)
{
    const char* pName = pLayout->pName;
    String_140064800 tPath("data/global/ui/Layouts/");
    tPath.Append(pName);
    tPath.Append(SpriteMode_1405FC1C0() ? "HD.json" : ".json");
    return FileExists_140629860(tPath.pData);
}
