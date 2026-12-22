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

struct Tg_ { int a[4]; };
typedef const Tg_& Arg_;
struct Ref_
{
    Object_140B20340* pObject;
    Ref_() {}
    Ref_(Object_140B20340* p) : pObject(p) {}
    Ref_(Ref_&& o) : pObject(o.pObject) { o.pObject = nullptr; }
    ~Ref_()
    {
        if (pObject)
            sub_0000000140B1DD10(pObject);
    }
};
struct Raw_ { Object_140B20340* pObject; ~Raw_() {} };
Raw_ sub_0000000140B1BF20(void* pKey, Arg_ tArg);   // 0x0000000140B1BF20

// The value the object's provider gives, or the object's own; -1 without one.
// 0x0000000140B20340
int sub_0000000140B20340(void* pKey, Arg_ tArg)
{
    Ref_ tObject(sub_0000000140B1BF20(pKey, tArg).pObject);
    if (tObject.pObject)
    {
        if (Provider_140B20340* pProvider = tObject.pObject->pProvider)
        {
            int nValue;
            if (pProvider->pSource->GetValue(&nValue))
                return nValue;
        }
        else
            return tObject.pObject->nValue;
    }
    return -1;
}
