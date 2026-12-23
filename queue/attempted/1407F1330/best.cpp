// iblis: std:c++17
#include <atomic>
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// The characters of a shared text, after their count and length. The count is a std::atomic<int>: the original changes it
// with lock inc [p+8] and lock xadd [p+8].
struct __declspec(novtable) Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long nRefs;                    // 0x08
    int n0C;                                // 0x0C
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them

    __forceinline const char* Data() const
    {
        if (nLength < 0)
            return *(const char* const*)aText;
        return aText;
    }
    __forceinline unsigned int Length() const { return nLength & 0x3FFFFFFF; }
    __forceinline void AddRef() { ++*(std::atomic<int>*)&nRefs; }
    __forceinline void Release()
    {
        if ((*(std::atomic<int>*)&nRefs)-- == 1)
        {
            void (*const pfn)(void*, int) = (void (*)(void*, int))(*(void***)this)[0];
            pfn(this, 0);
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
__declspec(noalias) void sub_00000001407E5090(SharedRef_0000000140614050* pRef, const char* pText, unsigned int nLength);   // 0x00000001407E5090

// Holds a counted object.
struct Ref_1407F1330
{
    Shared_0000000140614050* pShared;       // 0x00

    __forceinline Ref_1407F1330() : pShared(nullptr) {}
    __forceinline Ref_1407F1330(const Ref_1407F1330& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Ref_1407F1330()
    {
        Shared_0000000140614050* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
};

// A named type: only the name is read here.
struct Type_1407F1330
{
    char pad00[0x18];
    Ref_1407F1330 tName;                    // 0x18
};

// A type, with another name for it, or the name alone.
struct Key_1407F1330
{
    Type_1407F1330* pType;                  // 0x00
    Ref_1407F1330 tName;                    // 0x08
};

// The name a key gives.
struct Name_1407F1330
{
    Shared_0000000140614050* pShared;       // 0x00

    __forceinline Name_1407F1330(const Key_1407F1330* pKey)
    {
        if (pKey->pType)
        {
            pShared = pKey->pType->tName.pShared;
            if (pShared)
                pShared->AddRef();
            Shared_0000000140614050* pOther = pKey->tName.pShared;
            const char* sz = pOther ? pOther->Data() : nullptr;
            if (sz && *sz)
                sub_00000001407E5090((SharedRef_0000000140614050*)this, pOther->Data(), pOther->Length());
        }
        else
        {
            pShared = pKey->tName.pShared;
            if (pShared)
                pShared->AddRef();
        }
    }
    __forceinline ~Name_1407F1330()
    {
        Shared_0000000140614050* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
};

struct Factory_1407F1330
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual bool ByName(const Name_1407F1330& tFrom, const Name_1407F1330& tTo, bool bCreate);   // 0x80

    bool ByKey(const Key_1407F1330* pFrom, const Key_1407F1330* pTo);
};

// Does what the function by two names does, with the names the two keys give.
// 0x00000001407F1330
bool Factory_1407F1330::ByKey(const Key_1407F1330* pFrom, const Key_1407F1330* pTo)
{
    const Name_1407F1330 tFrom(pFrom);
    const Name_1407F1330 tTo(pTo);
    return ByName(tFrom, tTo, true);
}
