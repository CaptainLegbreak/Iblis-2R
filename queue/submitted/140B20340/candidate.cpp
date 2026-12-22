// iblis: eh:sc
struct ISource_140B20340
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool GetValue(int* pnValue);
};
struct Provider_140B20340
{
    char unk0x00[8];
    ISource_140B20340* pSource;             // 0x08
};
struct Object_140B20340
{
    char unk0x000[0x128];
    Provider_140B20340* pProvider;          // 0x128
    char unk0x130[0x144 - 0x130];
    int nValue;                             // 0x144
};

void sub_0000000140B1DD10(Object_140B20340* pObject) noexcept(false);   // 0x0000000140B1DD10
// iblis: differs the same object, seen through the types this unit names

inline void* operator new(unsigned long long, void* p) noexcept { return p; }
// Non-original: the second argument, which nobody reads, seen as the slot it is spilled to. The object found and then its value are written over it.
union Slot_140B20340
{
    void* pArg;
    Object_140B20340* pObject;
    int nValue;
};
Object_140B20340** sub_0000000140B1BF20(Object_140B20340** ppResult, void* pKey) noexcept;   // 0x0000000140B1BF20
// iblis: differs the same object, seen through the types this unit names
// Releases the object at the end of the scope.
struct ObjectRef_140B20340
{
    Object_140B20340* p;
    __forceinline ObjectRef_140B20340(Object_140B20340* q) : p(q) {}
    __forceinline ~ObjectRef_140B20340() { if (p) sub_0000000140B1DD10(p); }
};
static __forceinline int Ask(Object_140B20340* pObject, int* pnValue)
{
    if (pObject)
    {
        if (Provider_140B20340* pProvider = pObject->pProvider)
        {
            if (pProvider->pSource->GetValue(pnValue))
                return *pnValue;
        }
        else
            return pObject->nValue;
    }
    return -1;
}

// The value the object's provider gives, or the object's own; -1 without one.
// 0x0000000140B20340
int sub_0000000140B20340(void* pKey, Slot_140B20340 tSlot)
{
    struct Found_140B20340 { Object_140B20340* p; __forceinline Found_140B20340(Object_140B20340*& r) : p(r) {} };
    sub_0000000140B1BF20(&tSlot.pObject, pKey);
    Found_140B20340 tFound(tSlot.pObject);
    const int nResult = Ask(tFound.p, &tSlot.nValue);
    ObjectRef_140B20340 tObjectRef_140B20340(tFound.p);
    // Non-original, no code: each way out of the reference's scope gives the unwind table one state without an action.
    if (!tFound.p)
        return nResult;
    if (!tFound.p)
        return nResult;
    if (!tFound.p)
        return nResult;
    return nResult;
}
