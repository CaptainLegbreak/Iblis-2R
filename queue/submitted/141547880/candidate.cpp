// Ported by tools/clone_port.py from the verified 0x000000014151EC40 (sub_000000014151EC40): the same code once relocations are masked.
// The compiler's atexit destructor of a global tagged slot: bit 0 set means the slot holds a heap pointer (tag
// cleared), otherwise the object lives in the slot itself. Destroys the object, then releases the slot.
struct sub_0000000140064930_Object
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
extern Tagged14005F1C0 g_0000000141C33E30;   // 0x0000000141C33E30

// 0x0000000141547880
void sub_0000000141547880()
{
    sub_0000000140064930_Object* pObject;
    if (g_0000000141C33E30.nValue & 1)
    {
        pObject = reinterpret_cast<sub_0000000140064930_Object*>(g_0000000141C33E30.nValue & ~1ull);
        if (pObject != nullptr)
        {
            goto destroy;
        }
        return;
    }
    pObject = reinterpret_cast<sub_0000000140064930_Object*>(&g_0000000141C33E30);
destroy:
    pObject->Destroy(0);
    sub_000000014005EF70(&g_0000000141C33E30);
}
