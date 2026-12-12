struct Target_14099EBA0
{
    virtual void Vfunc00();
    virtual void Vfunc01();
    virtual void Vfunc02();
    virtual void Vfunc03();
    virtual void Vfunc04();
    virtual void Vfunc05();
    virtual void Vfunc06();
    virtual void Vfunc07();
    virtual void Vfunc08();
    virtual void Vfunc09();
    virtual void Vfunc10();
    virtual void Vfunc11();
    virtual void Vfunc12();
    virtual void Vfunc13();
    virtual void Vfunc14();
    virtual void Vfunc15();
    virtual void Vfunc16();
    virtual void Vfunc17();
    virtual void Vfunc18();
    virtual void Vfunc19();
    virtual void Vfunc20();
    virtual void Vfunc21();
    virtual void Vfunc22();
    virtual void Vfunc23();
    virtual void Vfunc24();
    virtual void Vfunc25();
    virtual void Vfunc26();
    virtual void Vfunc27();
    virtual void Vfunc28();
    virtual void Vfunc29();
    virtual void Vfunc30();
    virtual void Vfunc31();
    virtual void* Send(void* pName, void* pArg2, void* pArg3, int nCount, void** ppValues);
};

struct Holder_14099EBA0
{
    char pad0[0x10];            // 0x00
    Target_14099EBA0* pTarget;  // 0x10
};

struct Source_14099EBA0
{
    char pad0[0x10];    // 0x00
    void* pValue;       // 0x10
};

struct Caller_14099EBA0
{
    char pad0[0x20];            // 0x00
    void* pName;                // 0x20
    char pad28[0x8];            // 0x28
    Source_14099EBA0* pSource;  // 0x30
};

// 0x000000014099EBA0
void* sub_000000014099EBA0(Caller_14099EBA0* pThis, Holder_14099EBA0* pHolder)
{
    void* pValue = pThis->pSource->pValue;
    return pHolder->pTarget->Send(pThis->pName, nullptr, nullptr, 1, &pValue);
}
