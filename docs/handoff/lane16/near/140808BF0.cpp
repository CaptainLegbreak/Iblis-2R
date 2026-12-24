// iblis: std:c++17
#include <atomic>
#include <stdlib.h>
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
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
__declspec(noalias) void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
struct Text_140797AD0;

// Holds a counted object.
struct Ref_140797AD0
{
    Shared_00000001405A5060* pShared;       // 0x00

    __forceinline Ref_140797AD0() : pShared(nullptr) {}
    __forceinline Ref_140797AD0(const Ref_140797AD0& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Ref_140797AD0()
    {
        Shared_00000001405A5060* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
    __forceinline Shared_00000001405A5060* operator->() const { return pShared; }
};

// A shared text.
struct Text_140797AD0
{
    Ref_140797AD0 tRef;                     // 0x00

    __forceinline Text_140797AD0() {}
    Text_140797AD0(const char* pText, int nLength);   // 0x0000000140773860
    // The characters to write to, once no other text shares them.
    __forceinline char* Writable()
    {
        if (tRef.pShared == nullptr)
            return nullptr;
        sub_0000000140773EC0((Ref*)this);
        return (char*)tRef->Data();
    }
    __forceinline Text_140797AD0& operator=(const Text_140797AD0& t)
    {
        Text_140797AD0 tNew(t);
        Shared_00000001405A5060* pOld = tRef.pShared;
        tRef.pShared = tNew.tRef.pShared;
        tNew.tRef.pShared = pOld;
        sub_00000001405AD780((SharedRef_00000001405A5060*)&tNew, nullptr);
        return *this;
    }
    __forceinline void Clear()
    {
        Text_140797AD0 tNew;
        Shared_00000001405A5060* pOld = tRef.pShared;
        tRef.pShared = tNew.tRef.pShared;
        tNew.tRef.pShared = pOld;
        sub_00000001405AD780((SharedRef_00000001405A5060*)&tNew, nullptr);
    }
};

struct Stream_140797AD0
{
    virtual void Slot00();
    virtual unsigned long long Read(void* pTo, unsigned long long nBytes);   // 0x08
};

// How many bytes follow the first one of a packed number, by its top three bits.
extern const unsigned char g_0000000141579AC0[8];   // 0x0000000141579AC0

// Reads a number of up to 29 bits, the high byte first: the top bits of the first byte say how many more follow.
__forceinline bool ReadPacked(Stream_140797AD0* pStream, unsigned int& nValue)
{
    unsigned int nRaw = 0;
    unsigned char* const pRaw = (unsigned char*)&nRaw;
    if (pStream->Read(pRaw, 1) != 1)
        return false;
    const unsigned int nMore = g_0000000141579AC0[pRaw[0] >> 5];
    if (nMore && pStream->Read(pRaw + 1, nMore) != nMore)
        return false;
    pRaw[0] &= 0xFF >> nMore;
    nValue = _byteswap_ulong(nRaw) >> ((3 - nMore) * 8);
    return true;
}

// Reads a text: its length, then its characters.
// 0x0000000140797AD0
bool sub_0000000140797AD0(Stream_140797AD0* pStream, Text_140797AD0& tText)
{
    tText.Clear();
    unsigned int nLength;
    if (!ReadPacked(pStream, nLength))
        return false;
    if (nLength != 0)
    {
        tText = Text_140797AD0(nullptr, nLength);
        char* const sz = tText.Writable();
        if (!sz)
            return false;
        if (pStream->Read(sz, nLength) != nLength)
            return false;
    }
    return true;
}
