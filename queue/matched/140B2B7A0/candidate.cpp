// Hands the object's pointer at 0x1B8 to the callback in the global pointer, clears it, and passes nResult back.
typedef void (*FreeFunc)(void* pValue);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

struct Object_140B2B7A0
{
    char unk0x000[0x1B8];
    void* pValue;   // 0x1B8
};

// 0x0000000140B2B7A0
int sub_0000000140B2B7A0(Object_140B2B7A0* pObject, int nResult)
{
    gpfn_00000001418A86E8(pObject->pValue);
    pObject->pValue = 0;
    return nResult;
}
