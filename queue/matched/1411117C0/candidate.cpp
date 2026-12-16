union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_1411117C0
{
    virtual void Destroy(unsigned int nFlags);
};

// A small-buffer callable: the held target sits inline in the tagged slot or on the heap.
struct Function_1411117C0
{
    Tagged14005F1C0 tTagged;   // 0x00
    char aStorage[0x20];       // 0x08

    ~Function_1411117C0()
    {
        Held_1411117C0* pHeld = tTagged.bHeap ? (Held_1411117C0*)(tTagged.nValue & ~1ull) : (Held_1411117C0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

// An optional value: destroyed if present, then marked empty.
template <class T>
struct Optional_1411117C0
{
    union
    {
        T tValue;
    };
    bool bHasValue;

    ~Optional_1411117C0()
    {
        if (bHasValue)
            tValue.~T();
        bHasValue = false;
    }
};

struct Pair_1411117C0
{
    unsigned long long nFirst;
    unsigned long long nSecond;
};

struct Object_1411117C0
{
    Optional_1411117C0<Pair_1411117C0> tFirst;      // 0x00
    Function_1411117C0 tOnFirst;             // 0x18
    Optional_1411117C0<Pair_1411117C0> tSecond;     // 0x40
    Function_1411117C0 tOnSecond;            // 0x58
    Optional_1411117C0<Pair_1411117C0> tThird;      // 0x80
    Function_1411117C0 tOnThird;             // 0x98
};

// Destroys the object's members in reverse order.
// 0x00000001411117C0
void sub_00000001411117C0(Object_1411117C0* pThis)
{
    pThis->~Object_1411117C0();
}
