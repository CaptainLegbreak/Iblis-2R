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
__declspec(noalias) void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
// The slash that ends a folder's path.
extern const char g_0000000141631240[2];   // 0x0000000141631240
__declspec(noalias) void sub_0000000140773F70(SharedRef_00000001405A5060* pRef, const char* pText, unsigned int nLength);   // 0x0000000140773F70

// Holds a counted object.
struct Ref_140790EB0
{
    Shared_00000001405A5060* pShared;       // 0x00

    __forceinline Ref_140790EB0() : pShared(nullptr) {}
    __forceinline Ref_140790EB0(const Ref_140790EB0& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Ref_140790EB0()
    {
        Shared_00000001405A5060* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
    __forceinline Shared_00000001405A5060* operator->() const { return pShared; }
};

// A shared text.
struct Text_140790EB0
{
    Ref_140790EB0 tRef;                     // 0x00

    __forceinline const char* Data() const { return tRef.pShared ? tRef->Data() : nullptr; }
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
    __forceinline bool EndsWith(char c) const
    {
        const Shared_00000001405A5060* p = tRef.pShared;
        const unsigned int n = p ? p->nLength & 0x3FFFFFFF : 0;
        return p->Data()[n - 1] == c;
    }
    __forceinline void Append(const char* sz, unsigned int n)
    {
        if (*sz)
            sub_0000000140773F70((SharedRef_00000001405A5060*)this, sz, n);
    }
    __forceinline Text_140790EB0& operator=(Text_140790EB0 t)
    {
        Shared_00000001405A5060* pOld = tRef.pShared;
        tRef.pShared = t.tRef.pShared;
        t.tRef.pShared = pOld;
        sub_00000001405AD780((SharedRef_00000001405A5060*)&t, nullptr);
        return *this;
    }
};

// Brings a path into its settled form.
__forceinline void Tidy(Text_140790EB0& tPath)
{
    if (!tPath.IsEmpty())
    {
        sub_000000014077F0A0(tPath.Writable());
        sub_0000000140773B60((String_140773B60**)&tPath);
    }
}

// A folder's path ends in a slash.
__forceinline Text_140790EB0 AsFolder(const Text_140790EB0& tPath)
{
    Text_140790EB0 tFolder = tPath;
    if (!tFolder.IsEmpty() && !tFolder.EndsWith('/'))
        tFolder.Append(g_0000000141631240, 1);
    return tFolder;
}

struct __declspec(novtable) Counted_140790EB0
{
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C

    __forceinline Counted_140790EB0() : nRefs(0), n0C(0) {}
    virtual void* Destruct(unsigned int nFlags);
};
// A set of files that goes by a path of its own.
struct Pack_140790EB0 : Counted_140790EB0
{
    Text_140790EB0 tPath;                   // 0x10
    Text_140790EB0 tFolder;                 // 0x18
    Text_140790EB0 tRealFolder;             // 0x20
    int n28;                                // 0x28
    bool b2C;                               // 0x2C

    Pack_140790EB0(const Text_140790EB0& tNewPath, const Text_140790EB0& tNewRealPath, bool bNew2C);
    virtual void* Destruct(unsigned int nFlags);   // 0x0000000140791100
};

// 0x0000000140790EB0
Pack_140790EB0::Pack_140790EB0(const Text_140790EB0& tNewPath, const Text_140790EB0& tNewRealPath, bool bNew2C)
    : tPath(tNewPath), n28(0), b2C(bNew2C)
{
    Tidy(tPath);
    tFolder = AsFolder(tPath);
    tRealFolder = AsFolder(tNewRealPath);
}
