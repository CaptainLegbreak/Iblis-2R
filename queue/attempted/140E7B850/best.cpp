extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_140E7B850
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
struct Ref_140E7B850
{
    Shared_140E7B850* p;                       // 0x00

    __forceinline static void Delete(Shared_140E7B850* pShared)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
    __forceinline Ref_140E7B850() : p(nullptr) {}
    __forceinline Ref_140E7B850(const Ref_140E7B850& tOther) : p(tOther.p)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
    __forceinline ~Ref_140E7B850()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            Delete(p);
    }
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Object_140E85E30
{
    virtual void Slot0();
    virtual void DeleteThis();
    long volatile nRefs;                        // 0x08
};
struct ObjectRef_140E7B850
{
    Object_140E85E30* p;                        // 0x00

    __forceinline ObjectRef_140E7B850(const ObjectRef_140E7B850& tOther) : p(tOther.p)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
    __forceinline ~ObjectRef_140E7B850()
    {
        Object_140E85E30* pObject = p;
        if (pObject && _InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
            pObject->DeleteThis();
    }
};
struct ObjectList_140E85E30
{
    Object_140E85E30** pData;                   // 0x00
    unsigned int nSize;                         // 0x08
};
struct Owner_140E85E30;
struct Context_140E85E30;
void sub_0000000140E85E30(Owner_140E85E30* pOwner, Context_140E85E30* pContext, ObjectList_140E85E30* pObjects);   // 0x0000000140E85E30

// Up to 32 objects waiting to be handed to their sink together.
struct Batch_140E7B850
{
    Ref_140E7B850 tSink;                        // 0x00
    unsigned int nFlags;                        // 0x08
    unsigned int nCount;                        // 0x0C
    char aStorage[32 * 8 + 7];                  // 0x10

    __forceinline ObjectRef_140E7B850* Data() { return (ObjectRef_140E7B850*)(((unsigned long long)aStorage + 7) & ~7ull); }
    __forceinline void Clear()
    {
        ObjectRef_140E7B850* pEnd = Data() + nCount;
        for (long long i = -(int)nCount; i < 0; ++i)
            pEnd[i].~ObjectRef_140E7B850();
        nCount = 0;
    }
    __forceinline void Flush()
    {
        ObjectList_140E85E30 tList = { (Object_140E85E30**)Data(), nCount };
        {
            Ref_140E7B850 tKeep(tSink);
            sub_0000000140E85E30((Owner_140E85E30*)&tKeep, nullptr, &tList);
        }
        Clear();
        if (!(nFlags & 1))
        {
            nFlags |= 0x80000000;
            if (!(nFlags & 2))
                tSink.p->Flush(0);
        }
    }
    void Add(const ObjectRef_140E7B850& tObject);
};

// Adds an object, handing the full batch over first.
// 0x0000000140E7B850
void Batch_140E7B850::Add(const ObjectRef_140E7B850& tObject)
{
    if (nCount == 32)
        Flush();
    unsigned int nIndex = nCount++;
    new (Data() + nIndex) ObjectRef_140E7B850(tObject);
}
