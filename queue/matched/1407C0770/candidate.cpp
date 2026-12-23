// Destroys the object held by a small-buffer holder (inline, or on the heap when the low bit of the first word is
// set), then releases the holder's storage.

struct HeldObject
{
    virtual ~HeldObject();
};

union SmallObjectHolder
{
    unsigned long long nStorage;    // 0x00: the object's vtable when inline, else its address | 1
    unsigned char nFlags;           // 0x00: bit 0 set when the object is on the heap
};

struct Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// 0x00000001407C0770
void sub_00000001407C0770(SmallObjectHolder* pHolder)
{
    HeldObject* pObject = (pHolder->nFlags & 1) ? (HeldObject*)(pHolder->nStorage & ~1ull) : (HeldObject*)pHolder;
    if (pObject)
    {
        pObject->~HeldObject();
        sub_000000014005F1C0((Tagged14005F1C0*)pHolder);
    }
}
