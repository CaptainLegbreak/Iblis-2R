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
struct Ref_14078A3F0
{
    Shared_00000001405A5060* pShared;       // 0x00

    __forceinline Ref_14078A3F0() : pShared(nullptr) {}
    __forceinline Ref_14078A3F0(const Ref_14078A3F0& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Ref_14078A3F0()
    {
        Shared_00000001405A5060* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
    __forceinline Shared_00000001405A5060* operator->() const { return pShared; }
};

// A shared text.
struct Text_14078A3F0
{
    Ref_14078A3F0 tRef;                     // 0x00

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
};

// Brings a path into its settled form.
__forceinline void Tidy(Text_14078A3F0& tPath)
{
    if (!tPath.IsEmpty())
    {
        sub_000000014077F0A0(tPath.Writable());
        sub_0000000140773B60((String_140773B60**)&tPath);
    }
}

struct Object_14078A3F0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    Text_14078A3F0 tPath;                   // 0x10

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
struct ObjectRef_14078A3F0
{
    Object_14078A3F0* pObject;              // 0x00

    __forceinline ObjectRef_14078A3F0(Object_14078A3F0* pNew) : pObject(pNew)
    {
        if (pObject)
            pObject->AddRef();
    }
    __forceinline ObjectRef_14078A3F0(const ObjectRef_14078A3F0& t) : pObject(t.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    __forceinline ~ObjectRef_14078A3F0()
    {
        Object_14078A3F0* pOld = pObject;
        if (pOld)
            pOld->Release();
    }
};
// A path below a set of files.
struct FullPath_14078A3F0
{
    ObjectRef_14078A3F0 tPack;              // 0x00
    Text_14078A3F0 tPath;                   // 0x08

    __forceinline FullPath_14078A3F0(const ObjectRef_14078A3F0& tNewPack, const Text_14078A3F0& tNewPath) : tPack(tNewPack), tPath(tNewPath)
    {
        Tidy(tPath);
    }
};
class System_14077AAA0
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual bool Slot48(const FullPath_14078A3F0& tPath);   // 0x48
};
extern System_14077AAA0* g_0000000141CFAF20;   // 0x0000000141CFAF20

struct Array_14078AA90
{
    ObjectRef_14078A3F0* pData;             // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
};
struct Map_14078AB00;
__declspec(noalias) void sub_000000014078AB00(Map_14078AB00* pMap, Array_14078AA90* pArray);   // 0x000000014078AB00
void sub_00000001407866A0(Object_14078A3F0* pObject);   // 0x00000001407866A0
void sub_0000000140777760(void* pThis);   // 0x0000000140777760

// Listener for changes to the sets of files. On event 1 it asks the system about every object's path within the set, and
// passes on the objects it says yes to.
// 0x000000014078A3F0
void sub_000000014078A3F0(Map_14078AB00* pObjects, Object_14078A3F0* pPack, int nEvent)
{
    if (!pObjects)
        return;
    if (nEvent == 1)
    {
        Array_14078AA90 tObjects = { nullptr, 0, 0 };
        sub_000000014078AB00(pObjects, &tObjects);
        const unsigned int nObjects = tObjects.nCount;
        const ObjectRef_14078A3F0* const pObjectRefs = tObjects.pData;
        for (unsigned int i = 0; i < nObjects; ++i)
        {
            const ObjectRef_14078A3F0 tObject = pObjectRefs[i];
            if (tObject.pObject)
            {
                System_14077AAA0* const pSystem = g_0000000141CFAF20;
                if (pSystem->Slot48(FullPath_14078A3F0(ObjectRef_14078A3F0(pPack), tObject.pObject->tPath)))
                    sub_00000001407866A0(tObject.pObject);
            }
        }
        sub_0000000140777760(&tObjects);
    }
}
