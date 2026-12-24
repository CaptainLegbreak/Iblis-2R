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
    long nRefs;                    // 0x08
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
__declspec(noalias) void sub_0000000140773F70(SharedRef_00000001405A5060* pRef, const char* pText, unsigned int nLength);   // 0x0000000140773F70

// Holds a counted object.
struct Ref_1407803B0
{
    Shared_00000001405A5060* pShared;       // 0x00

    __forceinline Ref_1407803B0() : pShared(nullptr) {}
    __forceinline Ref_1407803B0(const Ref_1407803B0& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Ref_1407803B0()
    {
        Shared_00000001405A5060* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
};

// A named type: only the name is read here.
struct Type_1407803B0
{
    char pad00[0x18];
    Ref_1407803B0 tName;                    // 0x18
};

// A type, with another name for it, or the name alone.
struct Key_1407803B0
{
    Type_1407803B0* pType;                  // 0x00
    Ref_1407803B0 tName;                    // 0x08
};

// The name a key gives.
struct Name_1407803B0
{
    Shared_00000001405A5060* pShared;       // 0x00

    __forceinline Name_1407803B0(const Key_1407803B0* pKey)
    {
        if (pKey->pType)
        {
            pShared = pKey->pType->tName.pShared;
            if (pShared)
                pShared->AddRef();
            Shared_00000001405A5060* pOther = pKey->tName.pShared;
            const char* sz = pOther ? pOther->Data() : nullptr;
            if (sz && *sz)
                sub_0000000140773F70((SharedRef_00000001405A5060*)this, pOther->Data(), pOther->Length());
        }
        else
        {
            pShared = pKey->tName.pShared;
            if (pShared)
                pShared->AddRef();
        }
    }
    __forceinline ~Name_1407803B0()
    {
        Shared_00000001405A5060* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
};

struct Factory_1407803B0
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
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual bool ByName(const Name_1407803B0& tName, bool bCreate);   // 0xA0

    bool ByKey(const Key_1407803B0* pKey);
};

// Does what the function by name does, with the name its key gives.
// 0x00000001407803B0
bool Factory_1407803B0::ByKey(const Key_1407803B0* pKey)
{
    return ByName(Name_1407803B0(pKey), true);
}
