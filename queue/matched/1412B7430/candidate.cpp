// 0x00000001412B7430  lane 2r-djd1
// Destructor of an object with two tagged callable slots (+0x18 and +0x40, destroyed in reverse order).
// A slot with bit 0 set holds a heap pointer (tag cleared); otherwise the callable lives in the slot.
// When there is a callable, it is destroyed and the slot is handed to sub_000000014005EF70.

struct sub_0000000140064930_Object
{
    virtual void Destroy(int nFlags);
};

// The tagged slot as sub_000000014005EF70 defines it.
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Callback_1412B7430
{
    Tagged14005F1C0 tSlot;                  // 0x00
    char aStorage[0x20];                    // 0x08

    ~Callback_1412B7430()
    {
        sub_0000000140064930_Object* pObject;
        if (tSlot.bHeap)
            pObject = (sub_0000000140064930_Object*)(tSlot.nValue & ~1ull);
        else
            pObject = (sub_0000000140064930_Object*)&tSlot;
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70(&tSlot);
        }
    }
};

struct Object_1412B7430
{
    char pad00[0x18];
    Callback_1412B7430 tFirst;              // 0x18
    Callback_1412B7430 tSecond;             // 0x40

    ~Object_1412B7430();
};

// 0x00000001412B7430
Object_1412B7430::~Object_1412B7430()
{
}
