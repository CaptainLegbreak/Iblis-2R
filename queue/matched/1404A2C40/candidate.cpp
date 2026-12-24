// When the object is in state 3 and the given owner is its own, either restarts it through sub_00000001404A1590 (on its
// base 8 bytes below) or, in modes 1 and 3, sets the mode at +0x20328 to 3.
struct State_1404A1590;
void sub_00000001404A1590(State_1404A1590* pState);   // 0x00000001404A1590

struct sub_00000001404A2C40_Object
{
    char pad0x00[0xC];
    int nState;                             // 0x0C
    void* pOwner;                           // 0x10
    char pad0x18[0x20328 - 0x18];
    int nMode;                              // 0x20328
};

// 0x00000001404A2C40
void sub_00000001404A2C40(sub_00000001404A2C40_Object* pObject, void* pOwner)
{
    if (pObject->nState == 3 && pObject->pOwner == pOwner && pOwner)
    {
        if (pObject->nMode == 1 || pObject->nMode == 3)
        {
            pObject->nMode = 3;
        }
        else
        {
            sub_00000001404A1590((State_1404A1590*)((char*)pObject - 8));
        }
    }
}
