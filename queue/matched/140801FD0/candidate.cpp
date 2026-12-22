// iblis: std:c++17
#include <atomic>
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// The characters of a shared text, after their count and length. The count is a std::atomic<int>: the original changes it
// with lock inc [p+8] and lock xadd [p+8].
struct Shared_0000000140614050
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
            if (g_0000000141DE7278)
                g_0000000141DE7278(this, 0);
            else
                sub_00000001407E3030(this, 0);
        }
    }
};
struct Ref;
__declspec(noalias) void sub_00000001407E4FE0(Ref* pString);   // 0x00000001407E4FE0
void sub_00000001407F01C0(const char* sz);   // 0x00000001407F01C0
struct String_1407E4C80;
__declspec(noalias) void sub_00000001407E4C80(String_1407E4C80** pString);   // 0x00000001407E4C80
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
__declspec(noalias) void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0
// The slash that ends a folder's path.
extern const char g_000000014171D2C4[2];   // 0x000000014171D2C4
__declspec(noalias) void sub_00000001407E5090(SharedRef_0000000140614050* pRef, const char* pText, unsigned int nLength);   // 0x00000001407E5090

// Holds a counted object.
struct Ref_140801FD0
{
    Shared_0000000140614050* pShared;       // 0x00

    __forceinline Ref_140801FD0() : pShared(nullptr) {}
    __forceinline Ref_140801FD0(const Ref_140801FD0& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Ref_140801FD0()
    {
        Shared_0000000140614050* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
    __forceinline Shared_0000000140614050* operator->() const { return pShared; }
};

// A shared text.
struct Text_140801FD0
{
    Ref_140801FD0 tRef;                     // 0x00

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
        sub_00000001407E4FE0((Ref*)this);
        return (char*)tRef->Data();
    }
    __forceinline bool EndsWith(char c) const
    {
        const Shared_0000000140614050* p = tRef.pShared;
        const unsigned int n = p ? p->nLength & 0x3FFFFFFF : 0;
        return p->Data()[n - 1] == c;
    }
    __forceinline void Append(const char* sz, unsigned int n)
    {
        if (*sz)
            sub_00000001407E5090((SharedRef_0000000140614050*)this, sz, n);
    }
    __forceinline Text_140801FD0& operator=(Text_140801FD0 t)
    {
        Shared_0000000140614050* pOld = tRef.pShared;
        tRef.pShared = t.tRef.pShared;
        t.tRef.pShared = pOld;
        sub_000000014061D0E0((SharedRef_0000000140614050*)&t, nullptr);
        return *this;
    }
};

// Brings a path into its settled form.
__forceinline void Tidy(Text_140801FD0& tPath)
{
    if (!tPath.IsEmpty())
    {
        sub_00000001407F01C0(tPath.Writable());
        sub_00000001407E4C80((String_1407E4C80**)&tPath);
    }
}

// A folder's path ends in a slash.
__forceinline Text_140801FD0 AsFolder(const Text_140801FD0& tPath)
{
    Text_140801FD0 tFolder = tPath;
    if (!tFolder.IsEmpty() && !tFolder.EndsWith('/'))
        tFolder.Append(g_000000014171D2C4, 1);
    return tFolder;
}

struct __declspec(novtable) Counted_140801FD0
{
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C

    __forceinline Counted_140801FD0() : nRefs(0), n0C(0) {}
    virtual void* Destruct(unsigned int nFlags);
};
// A set of files that goes by a path of its own.
struct Pack_140801FD0 : Counted_140801FD0
{
    Text_140801FD0 tPath;                   // 0x10
    Text_140801FD0 tFolder;                 // 0x18
    Text_140801FD0 tRealFolder;             // 0x20
    int n28;                                // 0x28
    bool b2C;                               // 0x2C

    Pack_140801FD0(const Text_140801FD0& tNewPath, const Text_140801FD0& tNewRealPath, bool bNew2C);
    virtual void* Destruct(unsigned int nFlags);   // 0x0000000140802220
};

// 0x0000000140801FD0
Pack_140801FD0::Pack_140801FD0(const Text_140801FD0& tNewPath, const Text_140801FD0& tNewRealPath, bool bNew2C)
    : tPath(tNewPath), n28(0), b2C(bNew2C)
{
    Tidy(tPath);
    tFolder = AsFolder(tPath);
    tRealFolder = AsFolder(tNewRealPath);
}
