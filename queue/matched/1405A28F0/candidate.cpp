// 0x00000001405A28F0: move-constructs an object from pOther and leaves pOther's pointer at 0x118 empty.

struct String_140035890;

String_140035890* sub_00000001401B0520(String_140035890* pTo, String_140035890* pFrom);   // 0x00000001401B0520
struct Payload_1402A5F00
{
    char data[0xB8];

    Payload_1402A5F00(const Payload_1402A5F00& other);   // 0x00000001402A5050
};

struct Object_1405A28F0
{
    void* pFirst;               // 0x00
    void* pLast;                // 0x08
    void* pCapacity;            // 0x10
    Payload_1402A5F00 tSecond;  // 0x18
    char aThird[0x48];          // 0xD0
    void* pOwned;               // 0x118
};

void sub_00000001405A32A0(Object_1405A28F0* pThis, Object_1405A28F0* pOther);   // 0x00000001405A32A0

// 0x00000001405A28F0
Object_1405A28F0* sub_00000001405A28F0(Object_1405A28F0* pThis, Object_1405A28F0* pOther)
{
    pThis->pFirst = 0;
    pThis->pLast = 0;
    pThis->pCapacity = 0;
    sub_00000001405A32A0(pThis, pOther);
    pThis->tSecond.Payload_1402A5F00::Payload_1402A5F00(pOther->tSecond);
    sub_00000001401B0520((String_140035890*)pThis->aThird, (String_140035890*)pOther->aThird);
    pThis->pOwned = pOther->pOwned;
    pOther->pOwned = 0;
    return pThis;
}
