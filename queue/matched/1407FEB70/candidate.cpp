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
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
// Assigns a new shared object: takes a reference to it and drops the old one, destroying and freeing it on the last.
// 0x000000014061D0E0
__declspec(noinline) void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared)
{
    Shared_0000000140614050* pOld = pRef->pShared;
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
        if (g_0000000141DE7278)
            g_0000000141DE7278(pOld, 0);
        else
            sub_00000001407E3030(pOld, 0);
    }
}
struct String_1407E4900;
String_1407E4900* sub_00000001407E4900(String_1407E4900* pString, const char* pText);   // 0x00000001407E4900

// A shared text.
struct Text_1407FEB70
{
    Shared_0000000140614050* p;             // 0x00

    __forceinline Text_1407FEB70() : p(nullptr) {}
    __forceinline Text_1407FEB70(Text_1407FEB70&& t) : p(nullptr) { *this = (Text_1407FEB70&&)t; }
    __forceinline Text_1407FEB70& operator=(Text_1407FEB70&& t)
    {
        Shared_0000000140614050* pOld = p;
        p = t.p;
        t.p = pOld;
        sub_000000014061D0E0((SharedRef_0000000140614050*)&t, nullptr);
        return *this;
    }
    __forceinline ~Text_1407FEB70()
    {
        if (p)
            p->Release();
    }
};
struct Raw_1407FEB70
{
    Shared_0000000140614050* p;             // 0x00

    __forceinline ~Raw_1407FEB70()
    {
        if (p)
            p->Release();
    }
};
__forceinline Text_1407FEB70 Make_1407FEB70(const char* sz)
{
    Raw_1407FEB70 tRaw;
    return Text_1407FEB70((Text_1407FEB70&&)*sub_00000001407E4900((String_1407E4900*)&tRaw, sz));
}

// Gives the name of a thread pool.
// 0x00000001407FEB70
void sub_00000001407FEB70(void* pPool, Text_1407FEB70* pName)
{
    *pName = Make_1407FEB70("(User Thread Pool)");
}
