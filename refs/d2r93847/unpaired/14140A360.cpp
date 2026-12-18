// Stores the int (+0x28) and two pointers (+0x30, +0x38) it is given; a non-zero int also sets the state at +0x08
// to 4.

struct sub_000000014140A360_Object
{
    char _unk0x00[0x08];
    int nState;                                      // +0x08
    char _unk0x0C[0x1C];
    int nValue;                                      // +0x28
    void* pField30;                                  // +0x30
    void* pField38;                                  // +0x38
};

// 0x000000014140A360
void sub_000000014140A360(sub_000000014140A360_Object* pObject, int nValue, void* pField30, void* pField38)
{
    pObject->pField30 = pField30;
    pObject->nValue = nValue;
    pObject->pField38 = pField38;
    if (nValue)
    {
        pObject->nState = 4;
    }
}
