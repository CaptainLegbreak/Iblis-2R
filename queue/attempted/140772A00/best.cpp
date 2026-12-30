#include <intrin.h>
#include <new>
#include <atomic>

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x140772820, 0x140797890)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Place {};
inline void* operator new(unsigned long long, void* pWhere, Place) noexcept { return pWhere; }

inline void* Alloc_140772A00(unsigned long long nSize, unsigned long long nAlign)
{
    if (nSize == 0)
        return nullptr;
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}
inline void Free_140772A00(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}
struct String_1407737E0;
// The characters of a shared text, after their count and length.
struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[16];                         // 0x20: the characters, or the address of them

    __forceinline char* Data()
    {
        char* sz = aText;
        if (nLength >= 0)
            return sz;
        return *(char**)sz;
    }
    __forceinline void AddRef() { ++*(std::atomic<int>*)&nRefs; }
    __forceinline void Release()
    {
        if ((*(std::atomic<int>*)&nRefs)-- == 1)
        {
            Destroy(0);
            Free_140772A00(this);
        }
    }
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
__declspec(noalias) void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
struct NoInit_140772A00 {};
struct Ref_140772A00 : SharedRef_00000001405A5060
{
    __forceinline Ref_140772A00() { pShared = nullptr; }
    __forceinline Ref_140772A00(Shared_00000001405A5060* p) { pShared = p; if (p) p->AddRef(); }
    __forceinline Ref_140772A00(const Ref_140772A00& t) { pShared = t.pShared; if (pShared) pShared->AddRef(); }
    __forceinline Ref_140772A00(NoInit_140772A00) {}
    // Assigns by value: the parameter carries the old text away.
    __forceinline void Take(Ref_140772A00 t)
    {
        Shared_00000001405A5060* const pOld = pShared;
        pShared = t.pShared;
        t.pShared = pOld;
        sub_00000001405AD780(&t, nullptr);
        t.Leave();
        t.pShared = nullptr;
    }
    __forceinline void Leave()
    {
        if (pShared && (*(std::atomic<int>*)&pShared->nRefs)-- == 1)
        {
            Shared_00000001405A5060* const p = pShared;
            p->Destroy(0);
            Free_140772A00(p);
        }
    }
    __forceinline void Drop() { Shared_00000001405A5060* const p = pShared; if (p) p->Release(); pShared = nullptr; }
    __forceinline ~Ref_140772A00() { Shared_00000001405A5060* const p = pShared; if (p) p->Release(); }
};

extern int g_0000000141C48F60;   // 0x0000000141C48F60
struct Index_140772A00
{
    int nIndex;

    __forceinline bool IsValid() const { return nIndex != g_0000000141C48F60; }
};
struct View_140772010 { const char* pText; int nLength; };
String_1407737E0* sub_0000000140772010(View_140772010* pView, String_1407737E0* pOut);   // 0x0000000140772010

struct Value_140772A00
{
    double a[3];
};
struct Entry_140772A00
{
    Ref_140772A00 tKey;                         // 0x00
    Value_140772A00 tValue;                     // 0x08
    unsigned char nState;               // 0x20
    char aPad21[7];

    __forceinline Entry_140772A00(const Ref_140772A00& t, const Value_140772A00& v) : tKey(t), tValue(v), nState(0) {}
};
struct Entry_140773310;
struct Index_140773310 { int nIndex; };
struct Table_140773310
{
    Index_140773310 sub_0000000140773310(const Entry_140773310& tEntry);   // 0x0000000140773310
};
struct Key_140773420;
struct Index_140773420 { int nIndex; };
struct Table_140773420
{
    Index_140773420 sub_0000000140773420(const Key_140773420& tKey);   // 0x0000000140773420
};
struct Array_140773140;
void sub_0000000140773140(Array_140773140* self);   // 0x0000000140773140
struct Array_140773200
{
    void* pData;                        // 0x00
    unsigned int nCount;                // 0x08
    unsigned int nUsed;                 // 0x0C

    Array_140773200(unsigned int nCount);   // 0x0000000140773200
};
struct Map_140772A00
{
    Entry_140772A00* pSlots;                    // 0x00
    unsigned int nCapacity;             // 0x08
    unsigned int nUsed;                 // 0x0C

    __forceinline Index_140773310 Put(const Entry_140772A00& t)
    {
        return reinterpret_cast<Table_140773310*>(this)->sub_0000000140773310(reinterpret_cast<const Entry_140773310&>(t));
    }
    __forceinline bool Rehash(unsigned int nWant)
    {
        Array_140773200 tNew(nWant);
        bool bDone = tNew.nCount >= nWant;
        if (bDone)
        {
            for (unsigned int i = 0; i < nCapacity; ++i)
            {
                const Entry_140772A00& t = pSlots[i];
                if (t.nState == 0 && reinterpret_cast<Map_140772A00*>(&tNew)->Put(t).nIndex == g_0000000141C48F60)
                {
                    bDone = false;
                    break;
                }
            }
            if (bDone)
            {
                void* const pOld = pSlots;
                pSlots = static_cast<Entry_140772A00*>(tNew.pData);
                tNew.pData = pOld;
                unsigned int n = nCapacity;
                nCapacity = tNew.nCount;
                tNew.nCount = n;
                n = nUsed;
                nUsed = tNew.nUsed;
                tNew.nUsed = n;
            }
        }
        sub_0000000140773140(reinterpret_cast<Array_140773140*>(&tNew));
        return bDone;
    }
    __forceinline Index_140773310 Insert(const Entry_140772A00& t)
    {
        if (nUsed * 2 + 1 > nCapacity)
        {
            const unsigned int nMore = nCapacity * 2;
            unsigned int nWant = 32;
            if (nMore >= nWant)
                nWant = nMore;
            if (!Rehash(nWant))
                return *reinterpret_cast<const Index_140773310*>(&g_0000000141C48F60);
        }
        return Put(t);
    }
    bool Add(const View_140772010& tName, const Value_140772A00& tValue);
};

// Adds a value under a name; answers false when the name is there already or there is no room.
// 0x0000000140772A00
bool Map_140772A00::Add(const View_140772010& tName, const Value_140772A00& tValue)
{
    if (reinterpret_cast<Table_140773420*>(this)->sub_0000000140773420(reinterpret_cast<const Key_140773420&>(tName)).nIndex != g_0000000141C48F60)
        return false;
    NoInit_140772A00 tNo;
    Ref_140772A00 tText(tNo);
    sub_0000000140772010(const_cast<View_140772010*>(&tName), reinterpret_cast<String_1407737E0*>(&tText));
    Index_140773310 tIndex;
    {
        Value_140772A00 v = tValue;
        Entry_140772A00 tEntry(tText, v);
        tIndex = Insert(tEntry);
    }
    return tIndex.nIndex != g_0000000141C48F60;
}
