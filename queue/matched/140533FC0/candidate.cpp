// 0x0000000140533FC0: move-constructs an object from pOther and leaves pOther's pointer at 0x118 empty.

struct String_1400357E0;

String_1400357E0* sub_0000000140172BD0(String_1400357E0* pTo, String_1400357E0* pFrom);   // 0x0000000140172BD0
struct Payload_14025E1B0
{
    char data[0xB8];

    Payload_14025E1B0(const Payload_14025E1B0& other);   // 0x000000014025D300
};

struct Array_140534970
{
    void* pFirst;               // 0x00
    void* pLast;                // 0x08
    void* pCapacity;            // 0x10
    Payload_14025E1B0 tSecond;  // 0x18
    char aThird[0x48];          // 0xD0
    void* pOwned;               // 0x118
};

void sub_0000000140534970(Array_140534970* pThis, Array_140534970* pOther);   // 0x0000000140534970

// 0x0000000140533FC0
Array_140534970* sub_0000000140533FC0(Array_140534970* pThis, Array_140534970* pOther)
{
    pThis->pFirst = 0;
    pThis->pLast = 0;
    pThis->pCapacity = 0;
    sub_0000000140534970(pThis, pOther);
    pThis->tSecond.Payload_14025E1B0::Payload_14025E1B0(pOther->tSecond);
    sub_0000000140172BD0((String_1400357E0*)pThis->aThird, (String_1400357E0*)pOther->aThird);
    pThis->pOwned = pOther->pOwned;
    pOther->pOwned = 0;
    return pThis;
}
