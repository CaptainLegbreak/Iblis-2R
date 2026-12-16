// Hands the object's three pointers (0x6E8, 0x6E0, 0x700) to the release callback in the global pointer,
// clearing each, and returns 0.
typedef void (*Callback_140BA5750)(void* pValue);
extern Callback_140BA5750 gpfn_0000000141997548;   // 0x0000000141997548

struct Object_140BA5750
{
    char unk0x000[0x6E0];
    void* pSecond;   // 0x6E0
    void* pFirst;    // 0x6E8
    char unk0x6F0[0x700 - 0x6F0];
    void* pThird;    // 0x700
};

// 0x0000000140BA5750
int sub_0000000140BA5750(void* pUnused, Object_140BA5750* pObject)
{
    gpfn_0000000141997548(pObject->pFirst);
    pObject->pFirst = 0;
    gpfn_0000000141997548(pObject->pSecond);
    pObject->pSecond = 0;
    gpfn_0000000141997548(pObject->pThird);
    pObject->pThird = 0;
    return 0;
}
