// At exit: destroys the object behind the tagged global at 0x00000001426220F0 (the heap object when bit 0
// is set, else the inline one) and then releases the tagged pointer itself.
struct Object_1415DB140
{
    virtual void Destroy(bool bFree);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
extern Tagged14005F1C0 g_00000001426220F0;   // 0x00000001426220F0

// 0x00000001415DB140
void sub_00000001415DB140()
{
    unsigned long long nValue = g_00000001426220F0.nValue;
    Object_1415DB140* pObject = !(nValue & 1)
        ? (Object_1415DB140*)&g_00000001426220F0
        : (Object_1415DB140*)(nValue & ~1ull);
    if (!pObject)
        return;
    pObject->Destroy(false);
    sub_000000014005F1C0(&g_00000001426220F0);
}
