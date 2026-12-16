struct Node_140DE4C10
{
    char pad000[0x1C0];
    unsigned int nFlags;                     // 0x1C0
};

struct Object_140DE4C10
{
    char pad00[0x38];
    void* p38;                               // 0x38
    Node_140DE4C10* p40;                     // 0x40
    char pad48[0x04];
    unsigned int nFlags;                     // 0x4C
    char pad50[0x38];
    Node_140DE4C10* p88;                     // 0x88
    char pad90[0x1E0];
    Node_140DE4C10* p270;                    // 0x270
    char pad278[0x220];
    Node_140DE4C10* p498;                    // 0x498
    Node_140DE4C10* p4A0;                    // 0x4A0
    Node_140DE4C10* p4A8;                    // 0x4A8
    char pad4B0[0x08];
    Node_140DE4C10* p4B8;                    // 0x4B8
};

// Unless the object has flag 0x20, sets flag 2 on each of its nodes that exist (the one at 0x270 only when 0x38 is
// set). Always returns 0.
// 0x0000000140DE4C10
int sub_0000000140DE4C10(Object_140DE4C10* pObject)
{
    if (!(pObject->nFlags & 0x20))
    {
        pObject->p88->nFlags |= 2;
        if (pObject->p38 && pObject->p270)
            pObject->p270->nFlags |= 2;
        if (pObject->p498)
            pObject->p498->nFlags |= 2;
        if (pObject->p4A0)
            pObject->p4A0->nFlags |= 2;
        if (pObject->p4A8)
            pObject->p4A8->nFlags |= 2;
        if (pObject->p4B8)
            pObject->p4B8->nFlags |= 2;
        if (pObject->p40)
            pObject->p40->nFlags |= 2;
    }
    return 0;
}
