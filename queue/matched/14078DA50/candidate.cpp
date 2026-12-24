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
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
// Assigns a new shared object: takes a reference to it and drops the old one, destroying and freeing it on the last.
// 0x00000001405AD780
__declspec(noinline) void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared)
{
    Shared_00000001405A5060* pOld = pRef->pShared;
    if (pShared == pOld)
    {
        return;
    }
    if (pShared)
    {
        pShared->AddRef();
        pOld = pRef->pShared;
    }
    pRef->pShared = pShared;
    if (pOld && (*(std::atomic<int>*)&pOld->nRefs)-- == 1)
    {
        pOld->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pOld, 0);
        else
            sub_0000000140771F10(pOld, 0);
    }
}
struct String_1407737E0;
String_1407737E0* sub_00000001407737E0(String_1407737E0* pString, const char* pText);   // 0x00000001407737E0

// A shared text.
struct Text_14078DA50
{
    Shared_00000001405A5060* p;             // 0x00

    __forceinline Text_14078DA50() : p(nullptr) {}
    __forceinline Text_14078DA50(Text_14078DA50&& t) : p(nullptr) { *this = (Text_14078DA50&&)t; }
    __forceinline Text_14078DA50& operator=(Text_14078DA50&& t)
    {
        Shared_00000001405A5060* pOld = p;
        p = t.p;
        t.p = pOld;
        sub_00000001405AD780((SharedRef_00000001405A5060*)&t, nullptr);
        return *this;
    }
    __forceinline ~Text_14078DA50()
    {
        if (p)
            p->Release();
    }
};
struct Raw_14078DA50
{
    Shared_00000001405A5060* p;             // 0x00

    __forceinline ~Raw_14078DA50()
    {
        if (p)
            p->Release();
    }
};
__forceinline Text_14078DA50 Make_14078DA50(const char* sz)
{
    Raw_14078DA50 tRaw;
    return Text_14078DA50((Text_14078DA50&&)*sub_00000001407737E0((String_1407737E0*)&tRaw, sz));
}

// Gives the name of a thread pool.
// 0x000000014078DA50
void sub_000000014078DA50(void* pPool, Text_14078DA50* pName)
{
    *pName = Make_14078DA50("(User Thread Pool)");
}
