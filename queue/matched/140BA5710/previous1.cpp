// Hands the object's pointer at 0x1B8 to the callback in the global pointer, clears it, and passes nResult back.
typedef void (*Callback_140BA5710)(void* pValue);
extern Callback_140BA5710 gpfn_0000000141997548;   // 0x0000000141997548

struct Object_140BA5710
{
    char unk0x000[0x1B8];
    void* pValue;   // 0x1B8
};

// 0x0000000140BA5710
int sub_0000000140BA5710(Object_140BA5710* pObject, int nResult)
{
    gpfn_0000000141997548(pObject->pValue);
    pObject->pValue = 0;
    return nResult;
}
