union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_14108D3E0
{
    virtual void Destroy(unsigned int nFlags);
};

// A small-buffer callable: the held target sits inline in the tagged slot or on the heap.
struct Function_14108D3E0
{
    Tagged14005F1C0 tTagged;   // 0x00
    char aStorage[0x20];       // 0x08

    ~Function_14108D3E0()
    {
        Held_14108D3E0* pHeld = tTagged.bHeap ? (Held_14108D3E0*)(tTagged.nValue & ~1ull) : (Held_14108D3E0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};

// An optional value: destroyed if present, then marked empty.
template <class T>
struct Optional_14108D3E0
{
    union
    {
        T tValue;
    };
    bool bHasValue;

    ~Optional_14108D3E0()
    {
        if (bHasValue)
            tValue.~T();
        bHasValue = false;
    }
};

struct Pair_14108D3E0
{
    unsigned long long nFirst;
    unsigned long long nSecond;
};

struct Object_14108D3E0
{
    Optional_14108D3E0<Pair_14108D3E0> tFirst;      // 0x00
    Function_14108D3E0 tOnFirst;             // 0x18
    Optional_14108D3E0<Pair_14108D3E0> tSecond;     // 0x40
    Function_14108D3E0 tOnSecond;            // 0x58
    Optional_14108D3E0<Pair_14108D3E0> tThird;      // 0x80
    Function_14108D3E0 tOnThird;             // 0x98
};

// Destroys the object's members in reverse order.
// 0x000000014108D3E0
void sub_000000014108D3E0(Object_14108D3E0* pThis)
{
    pThis->~Object_14108D3E0();
}
