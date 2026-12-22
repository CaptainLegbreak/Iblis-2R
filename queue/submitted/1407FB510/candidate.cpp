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

// Holds a counted object.
struct Ref_1407FB510
{
    Shared_0000000140614050* pShared;       // 0x00

    __forceinline Ref_1407FB510() : pShared(nullptr) {}
    __forceinline Ref_1407FB510(const Ref_1407FB510& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->AddRef();
    }
    __forceinline ~Ref_1407FB510()
    {
        Shared_0000000140614050* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
    __forceinline Shared_0000000140614050* operator->() const { return pShared; }
};

// A shared text.
struct Text_1407FB510
{
    Ref_1407FB510 tRef;                     // 0x00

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
};

// Brings a path into its settled form.
__forceinline void Tidy(Text_1407FB510& tPath)
{
    if (!tPath.IsEmpty())
    {
        sub_00000001407F01C0(tPath.Writable());
        sub_00000001407E4C80((String_1407E4C80**)&tPath);
    }
}

struct Object_1407FB510
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    Text_1407FB510 tPath;                   // 0x10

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
struct ObjectRef_1407FB510
{
    Object_1407FB510* pObject;              // 0x00

    __forceinline ObjectRef_1407FB510(Object_1407FB510* pNew) : pObject(pNew)
    {
        if (pObject)
            pObject->AddRef();
    }
    __forceinline ObjectRef_1407FB510(const ObjectRef_1407FB510& t) : pObject(t.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    __forceinline ~ObjectRef_1407FB510()
    {
        Object_1407FB510* pOld = pObject;
        if (pOld)
            pOld->Release();
    }
};
// A path below a set of files.
struct FullPath_1407FB510
{
    ObjectRef_1407FB510 tPack;              // 0x00
    Text_1407FB510 tPath;                   // 0x08

    __forceinline FullPath_1407FB510(const ObjectRef_1407FB510& tNewPack, const Text_1407FB510& tNewPath) : tPack(tNewPack), tPath(tNewPath)
    {
        Tidy(tPath);
    }
};
class System_1407EBBC0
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
    virtual bool Slot48(const FullPath_1407FB510& tPath);   // 0x48
};
extern System_1407EBBC0* g_0000000141DEA128;   // 0x0000000141DEA128

struct Array_1407FBBB0
{
    ObjectRef_1407FB510* pData;             // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
};
struct Map_1407FBC20;
__declspec(noalias) void sub_00000001407FBC20(Map_1407FBC20* pMap, Array_1407FBBB0* pArray);   // 0x00000001407FBC20
void sub_00000001407F77C0(Object_1407FB510* pObject);   // 0x00000001407F77C0
void sub_00000001407E8880(void* pThis);   // 0x00000001407E8880

// Listener for changes to the sets of files. On event 1 it asks the system about every object's path within the set, and
// passes on the objects it says yes to.
// 0x00000001407FB510
void sub_00000001407FB510(Map_1407FBC20* pObjects, Object_1407FB510* pPack, int nEvent)
{
    if (!pObjects)
        return;
    if (nEvent == 1)
    {
        Array_1407FBBB0 tObjects = { nullptr, 0, 0 };
        sub_00000001407FBC20(pObjects, &tObjects);
        const unsigned int nObjects = tObjects.nCount;
        const ObjectRef_1407FB510* const pObjectRefs = tObjects.pData;
        for (unsigned int i = 0; i < nObjects; ++i)
        {
            const ObjectRef_1407FB510 tObject = pObjectRefs[i];
            if (tObject.pObject)
            {
                System_1407EBBC0* const pSystem = g_0000000141DEA128;
                if (pSystem->Slot48(FullPath_1407FB510(ObjectRef_1407FB510(pPack), tObject.pObject->tPath)))
                    sub_00000001407F77C0(tObject.pObject);
            }
        }
        sub_00000001407E8880(&tObjects);
    }
}
