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

// Holds a counted object.
struct Ref_140795AC0
{
    Shared_00000001405A5060* pShared;       // 0x00

    __forceinline Ref_140795AC0(const Ref_140795AC0& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Ref_140795AC0()
    {
        Shared_00000001405A5060* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
    __forceinline Shared_00000001405A5060* operator->() const { return pShared; }
};

// A shared text.
struct Text_140795AC0
{
    Ref_140795AC0 tRef;                     // 0x00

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
__forceinline void Tidy(Text_140795AC0& tPath)
{
    if (!tPath.IsEmpty())
    {
        sub_000000014077F0A0(tPath.Writable());
        sub_0000000140773B60((String_140773B60**)&tPath);
    }
}

// Characters that need not end in a zero.
struct TextView_140795AC0
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    __forceinline TextView_140795AC0(const Text_140795AC0& t) : pText(t.Data()), nLength(t.Length()) {}
};

struct Stream_140795AC0;
struct Result_140795AC0
{
    Stream_140795AC0* pStream;

    ~Result_140795AC0();
};
struct Files_140795AC0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual Result_140795AC0 Open(const TextView_140795AC0& tPath, bool bReal, void* p) = 0;   // 0x30
    Result_140795AC0 sub_0000000140795AC0(const Text_140795AC0& tGiven, bool bReal, void* p);
};

// Opens a file by its path: tidies a copy of the path, then the opener that takes characters does the work.
// 0x0000000140795AC0
Result_140795AC0 Files_140795AC0::sub_0000000140795AC0(const Text_140795AC0& tGiven, bool bReal, void* p)
{
    Text_140795AC0 tPath = tGiven;
    Tidy(tPath);
    return Open(TextView_140795AC0(tPath), bReal, p);
}
