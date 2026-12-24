// iblis: std:c++17
#include <atomic>
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// The characters of a shared text, after their count and length. The count is a std::atomic<int>: the original changes it
// with lock inc [p+8] and lock xadd [p+8].
struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them

    __forceinline const char* Data() const
    {
        const char* sz = aText;
        if (nLength >= 0)
            return sz;
        return *(const char* const*)sz;
    }
    __forceinline unsigned int Length() const { return nLength & 0x3FFFFFFF; }
    __forceinline void AddRef() { ++*(std::atomic<int>*)&nRefs; }
    __forceinline void Release()
    {
        if ((*(std::atomic<int>*)&nRefs)-- == 1)
        {
            Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(this, 0);
            else
                sub_0000000140771F10(this, 0);
        }
    }
};
struct Ref;
__declspec(noalias) void sub_0000000140773EC0(Ref* pString);   // 0x0000000140773EC0
void sub_000000014077F0A0(const char* sz);   // 0x000000014077F0A0
struct String_140773B60;
__declspec(noalias) void sub_0000000140773B60(String_140773B60** pString);   // 0x0000000140773B60
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
// Holds a counted object.
struct Ref_140E7ECD0
{
    Shared_00000001405A5060* pShared;       // 0x00

    __forceinline Ref_140E7ECD0() : pShared(nullptr) {}
    __forceinline Ref_140E7ECD0(const Ref_140E7ECD0& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline Ref_140E7ECD0(Ref_140E7ECD0&& t) : pShared(t.pShared) { t.pShared = nullptr; }
    __forceinline ~Ref_140E7ECD0()
    {
        Shared_00000001405A5060* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
    __forceinline Shared_00000001405A5060* operator->() const { return pShared; }
};

// A shared text.
struct Text_140E7ECD0
{
    Ref_140E7ECD0 tRef;                     // 0x00

    __forceinline const char* Data() const { return tRef.pShared ? tRef->Data() : nullptr; }
    __forceinline unsigned int Length() const { return tRef.pShared ? tRef->Length() : 0; }
    __forceinline bool IsEmpty() const
    {
        const char* sz = Data();
        return !sz || !*sz;
    }
    // The characters to write to, once no other text shares them.
    __forceinline char* Writable()
    {
        if (tRef.pShared == nullptr)
            return nullptr;
        sub_0000000140773EC0((Ref*)this);
        return (char*)tRef->Data();
    }
};

// Brings a path into its settled form.
__forceinline void Tidy(Text_140E7ECD0& tPath)
{
    if (!tPath.IsEmpty())
    {
        sub_000000014077F0A0(tPath.Writable());
        sub_0000000140773B60((String_140773B60**)&tPath);
    }
}

struct View_140E7ECD0
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    __forceinline View_140E7ECD0(const Text_140E7ECD0& t)
    {
        const Shared_00000001405A5060* p = t.tRef.pShared;
        pText = p ? p->Data() : nullptr;
        nLength = p ? p->Length() : 0;
    }
};

struct File_140E7EB50;
// The values that begin a file: their sizes, and whether it has to be converted.
struct Format_140E7EB50
{
    bool b0;                     // 0x00
    bool b1;                     // 0x01
    bool b2;                     // 0x02
    bool b3;                     // 0x03
    int n4;                                 // 0x04
    int n8;                                 // 0x08
    __forceinline Format_140E7EB50() : b0(true), b1(true), b2(true), b3(true), n4(0), n8(0) {}
};
bool sub_0000000140E7EB50(File_140E7EB50* pFile, const Format_140E7EB50* pFormat, int nArg3, bool* pConverted);   // 0x0000000140E7EB50
struct Loaders_140795C00
{
    __declspec(noalias) Text_140E7ECD0 sub_0000000140795C00(File_140E7EB50* pFile, const View_140E7ECD0& tPath, int nArg4, int nArg5);   // 0x0000000140795C00
};
void Work(Text_140E7ECD0* pOut, const void* p, int a, int b, int c, void* pArg4);
static __declspec(noinline) Text_140E7ECD0 sub_0000000140E7F2A0(const Text_140E7ECD0& tFile, const Format_140E7EB50& tFormat, void* pArg4)
{
    Text_140E7ECD0 tOut;
    Work(&tOut, tFile.tRef.pShared, *(const int*)&tFormat, tFormat.n4, tFormat.n8, pArg4);
    Work(&tOut, tFile.tRef.pShared, 1, tFormat.n4, tFormat.n8, pArg4);
    return tOut;
}


// 0x0000000140E7ECD0
Text_140E7ECD0 sub_0000000140E7ECD0(File_140E7EB50* pFile, const Text_140E7ECD0& tName, const Format_140E7EB50& tFormat, Loaders_140795C00* pLoaders, void* pArg6)
{
    Text_140E7ECD0 tPath = tName;
    Tidy(tPath);
    const View_140E7ECD0 tView(tPath);
    bool bConverted = false;
    if (!(tFormat.b3 & tFormat.b2 & tFormat.b1 & tFormat.b0 & (tFormat.n8 == 0)) && !sub_0000000140E7EB50(pFile, &tFormat, 0, &bConverted))
        return Text_140E7ECD0();
    Format_140E7EB50 tUsed = tFormat;
    if (bConverted)
    {
        tUsed.b0 = tUsed.b1 = tUsed.b2 = tUsed.b3 = true;
        tUsed.n8 = 0;
    }
    Text_140E7ECD0 tRead = pLoaders->sub_0000000140795C00(pFile, tView, 0, 0);
    if (!tRead.tRef.pShared)
        return Text_140E7ECD0();
    return sub_0000000140E7F2A0(tRead, tUsed, pArg6);
}
