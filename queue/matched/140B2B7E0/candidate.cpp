// Hands the object's three pointers (0x6E8, 0x6E0, 0x700) to the release callback in the global pointer,
// clearing each, and returns 0.
typedef void (*FreeFunc)(void* pValue);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

struct Object_140B2B7E0
{
    char unk0x000[0x6E0];
    void* pSecond;   // 0x6E0
    void* pFirst;    // 0x6E8
    char unk0x6F0[0x700 - 0x6F0];
    void* pThird;    // 0x700
};

// 0x0000000140B2B7E0
int sub_0000000140B2B7E0(void* pUnused, Object_140B2B7E0* pObject)
{
    gpfn_00000001418A86E8(pObject->pFirst);
    pObject->pFirst = 0;
    gpfn_00000001418A86E8(pObject->pSecond);
    pObject->pSecond = 0;
    gpfn_00000001418A86E8(pObject->pThird);
    pObject->pThird = 0;
    return 0;
}
