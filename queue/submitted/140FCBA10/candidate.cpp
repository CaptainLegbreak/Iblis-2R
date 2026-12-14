struct Matrix_140FCBA10
{
    float m[16];
};

struct Store_140FCB000
{
    unsigned char aUnknown00[0x30];
    unsigned char aItems[1];
};
extern Store_140FCB000 g_0000000142091C90;           // 0x0000000142091C90

struct Target_140FCBA10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void SetTransform(Matrix_140FCBA10* pMatrix);
};

struct Node_140FCBA10
{
    char _unk0x00[0x18];
    Target_140FCBA10* pTarget;                       // +0x18
    Store_140FCB000* pStore;                         // +0x20
};

// Pushes the node's transform (or the identity default) to its target; false when there is no target.
// 0x0000000140FCBA10
bool sub_0000000140FCBA10(Node_140FCBA10* pNode)
{
    Target_140FCBA10* pTarget = pNode->pTarget;
    if (!pTarget)
        return false;
    Store_140FCB000* pStore = pNode->pStore ? pNode->pStore : &g_0000000142091C90;
    Matrix_140FCBA10 tMatrix = *reinterpret_cast<Matrix_140FCBA10*>(pStore);
    pTarget->SetTransform(&tMatrix);
    return true;
}
