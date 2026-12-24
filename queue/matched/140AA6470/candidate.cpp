// iblis: eh:sc
struct ISource_140AA6470
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool GetValue(int* pnValue);
};
struct Provider_140AA6470
{
    char unk0x00[8];
    ISource_140AA6470* pSource;             // 0x08
};
struct Object_140AA6470
{
    char unk0x000[0x128];
    Provider_140AA6470* pProvider;          // 0x128
    char unk0x130[0x144 - 0x130];
    int nValue;                             // 0x144
};

void sub_0000000140AA3E40(Object_140AA6470* pObject) noexcept(false);   // 0x0000000140AA3E40
// iblis: differs the same object, seen through the types this unit names

inline void* operator new(unsigned long long, void* p) noexcept { return p; }
// Non-original: the second argument, which nobody reads, seen as the slot it is spilled to. The object found and then its value are written over it.
union Slot_140AA6470
{
    void* pArg;
    Object_140AA6470* pObject;
    int nValue;
};
Object_140AA6470** sub_0000000140AA2050(Object_140AA6470** ppResult, void* pKey) noexcept;   // 0x0000000140AA2050
// iblis: differs the same object, seen through the types this unit names
// Releases the object at the end of the scope.
struct ObjectRef_140AA6470
{
    Object_140AA6470* p;
    __forceinline ObjectRef_140AA6470(Object_140AA6470* q) : p(q) {}
    __forceinline ~ObjectRef_140AA6470() { if (p) sub_0000000140AA3E40(p); }
};
static __forceinline int Ask(Object_140AA6470* pObject, int* pnValue)
{
    if (pObject)
    {
        if (Provider_140AA6470* pProvider = pObject->pProvider)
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
// 0x0000000140AA6470
int sub_0000000140AA6470(void* pKey, Slot_140AA6470 tSlot)
{
    struct Found_140AA6470 { Object_140AA6470* p; __forceinline Found_140AA6470(Object_140AA6470*& r) : p(r) {} };
    sub_0000000140AA2050(&tSlot.pObject, pKey);
    Found_140AA6470 tFound(tSlot.pObject);
    const int nResult = Ask(tFound.p, &tSlot.nValue);
    ObjectRef_140AA6470 tObjectRef_140AA6470(tFound.p);
    // Non-original, no code: each way out of the reference's scope gives the unwind table one state without an action.
    if (!tFound.p)
        return nResult;
    if (!tFound.p)
        return nResult;
    if (!tFound.p)
        return nResult;
    return nResult;
}
