extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_140EFFB80
{
    virtual void Destroy(int nFlags);           // 0x00
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Flush(int nFlags);             // 0x28
    long volatile nRefs;                        // 0x08
};

// A counted reference.
struct Ref_140EFFB80
{
    Shared_140EFFB80* p;                       // 0x00

    __forceinline static void Delete(Shared_140EFFB80* pShared)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
    __forceinline Ref_140EFFB80() : p(nullptr) {}
    __forceinline Ref_140EFFB80(const Ref_140EFFB80& tOther) : p(tOther.p)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
    __forceinline ~Ref_140EFFB80()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            Delete(p);
    }
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Object_140F0A160
{
    virtual void Slot0();
    virtual void DeleteThis();
    long volatile nRefs;                        // 0x08
};
struct ObjectRef_140EFFB80
{
    Object_140F0A160* p;                        // 0x00

    __forceinline ObjectRef_140EFFB80(const ObjectRef_140EFFB80& tOther) : p(tOther.p)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
    __forceinline ~ObjectRef_140EFFB80()
    {
        Object_140F0A160* pObject = p;
        if (pObject && _InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
            pObject->DeleteThis();
    }
};
struct ObjectList_140F0A160
{
    Object_140F0A160** pData;                   // 0x00
    unsigned int nSize;                         // 0x08
};
struct Owner_140F0A160;
struct Context_140F0A160;
void sub_0000000140F0A160(Owner_140F0A160* pOwner, Context_140F0A160* pContext, ObjectList_140F0A160* pObjects);   // 0x0000000140F0A160

// Up to 32 objects waiting to be handed to their sink together.
struct Batch_140EFFB80
{
    Ref_140EFFB80 tSink;                        // 0x00
    unsigned int nFlags;                        // 0x08
    unsigned int nCount;                        // 0x0C
    char aStorage[32 * 8 + 7];                  // 0x10

    __forceinline ObjectRef_140EFFB80* Data() { return (ObjectRef_140EFFB80*)(((unsigned long long)aStorage + 7) & ~7ull); }
    __forceinline void Clear()
    {
        ObjectRef_140EFFB80* pEnd = Data() + nCount;
        for (long long i = -(int)nCount; i < 0; ++i)
            pEnd[i].~ObjectRef_140EFFB80();
        nCount = 0;
    }
    __forceinline void Flush()
    {
        ObjectList_140F0A160 tList = { (Object_140F0A160**)Data(), nCount };
        {
            Ref_140EFFB80 tKeep(tSink);
            sub_0000000140F0A160((Owner_140F0A160*)&tKeep, nullptr, &tList);
        }
        Clear();
        if (!(nFlags & 1))
        {
            nFlags |= 0x80000000;
            if (!(nFlags & 2))
                tSink.p->Flush(0);
        }
    }
    void Add(const ObjectRef_140EFFB80& tObject);
};

// Adds an object, handing the full batch over first.
// 0x0000000140EFFB80
void Batch_140EFFB80::Add(const ObjectRef_140EFFB80& tObject)
{
    if (nCount == 32)
        Flush();
    unsigned int nIndex = nCount++;
    new (Data() + nIndex) ObjectRef_140EFFB80(tObject);
}
