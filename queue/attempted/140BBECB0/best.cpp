struct Interface_140BBECB0
{
    virtual long QueryInterface(const void* pId, void** pp);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual void Slot3();
    virtual void Slot4(void* pOwner);       // 0x20
    virtual void Slot5(int n);              // 0x28
};
// iblis: differs its own unit names the object after itself
void sub_0000000140BBEC50(Interface_140BBECB0** pp);   // 0x0000000140BBEC50
void sub_00000001415A6141(Interface_140BBECB0** pp);   // 0x00000001415A6141
void sub_00000001415A613B(int n, void* pA, void* pB);   // 0x00000001415A613B
extern const char g_0000000141788DB0[];   // 0x0000000141788DB0
// Holds one reference to an interface.
struct Pointer_140BBECB0
{
    Interface_140BBECB0* p;                       // 0x00

    Pointer_140BBECB0() : p(nullptr) {}
    Pointer_140BBECB0(Interface_140BBECB0* q) : p(q) {}

    Interface_140BBECB0* operator->() const { return p; }
    Interface_140BBECB0** Address() { return &p; }
    Interface_140BBECB0* Query() const
    {
        Interface_140BBECB0* q = nullptr;
        if (p)
            p->QueryInterface(g_0000000141788DB0, (void**)&q);
        return q;
    }
};
struct Object_140BBECB0
{
    void* pNext;                            // 0x00
    unsigned int nMagic;                    // 0x08
    int nValue;                             // 0x0C
    Pointer_140BBECB0 tPointer;                   // 0x10

    Object_140BBECB0(int n);
};

// 0x0000000140BBECB0
Object_140BBECB0::Object_140BBECB0(int n) : pNext(nullptr), nMagic(0xAABBCCDD), nValue(n)
{
    sub_00000001415A6141(&tPointer.p);
    if (!tPointer.p)
    {
        sub_00000001415A613B(n, nullptr, nullptr);
        sub_00000001415A6141(&tPointer.p);
        return;
    }
    tPointer->Slot4(this);
    Pointer_140BBECB0 tOther(tPointer.Query());
    if (tOther.p)
        tOther->Slot5(0);
}

