// The compiler's atexit destructor of a global tagged slot: bit 0 set means the slot holds a heap pointer (tag
// cleared), otherwise the object lives in the slot itself. Destroys the object, then releases the slot.
struct sub_0000000140069E80_Object
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
extern Tagged14005F1C0 g_0000000141A88CE8;   // 0x0000000141A88CE8

// 0x00000001415B8A60
void sub_00000001415B8A60()
{
    sub_0000000140069E80_Object* pObject;
    if (g_0000000141A88CE8.nValue & 1)
    {
        pObject = reinterpret_cast<sub_0000000140069E80_Object*>(g_0000000141A88CE8.nValue & ~1ull);
        if (pObject != nullptr)
        {
            goto destroy;
        }
        return;
    }
    pObject = reinterpret_cast<sub_0000000140069E80_Object*>(&g_0000000141A88CE8);
destroy:
    pObject->Destroy(0);
    sub_000000014005F1C0(&g_0000000141A88CE8);
}
