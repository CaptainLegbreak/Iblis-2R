// 0x000000014133DEF0  lane 2r-djd1
// Destructor of an object with two tagged callable slots (+0x18 and +0x40, destroyed in reverse order).
// A slot with bit 0 set holds a heap pointer (tag cleared); otherwise the callable lives in the slot.
// When there is a callable, it is destroyed and the slot is handed to sub_000000014005F1C0.

struct sub_0000000140069E80_Object
{
    virtual void Destroy(int nFlags);
};

// The tagged slot as sub_000000014005F1C0 defines it.
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Callback_14133DEF0
{
    Tagged14005F1C0 tSlot;                  // 0x00
    char aStorage[0x20];                    // 0x08

    ~Callback_14133DEF0()
    {
        sub_0000000140069E80_Object* pObject;
        if (tSlot.bHeap)
            pObject = (sub_0000000140069E80_Object*)(tSlot.nValue & ~1ull);
        else
            pObject = (sub_0000000140069E80_Object*)&tSlot;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0(&tSlot);
        }
    }
};

struct Object_14133DEF0
{
    char pad00[0x18];
    Callback_14133DEF0 tFirst;              // 0x18
    Callback_14133DEF0 tSecond;             // 0x40

    ~Object_14133DEF0();
};

// 0x000000014133DEF0
Object_14133DEF0::~Object_14133DEF0()
{
}
