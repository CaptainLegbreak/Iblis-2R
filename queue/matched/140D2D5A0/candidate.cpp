struct Child_140D2D5A0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual int Notify(int nA, int nB, int nC, int nD);   // slot 44 (+0x160)
};
struct Node_140D2D5A0
{
    unsigned char pad0[0xe8];
    int nChildCount;                    // 0xe8
    unsigned char padEC[4];
    Child_140D2D5A0* apChildren[1];     // 0xf0
};
int sub_0000000140D101A0(Node_140D2D5A0* pThis, int nA, int nB, int nC, int nD);   // 0x0000000140D101A0

// Runs the node's own handler first; when it does not consume the event, passes it to every child.
// 0x0000000140D2D5A0
int sub_0000000140D2D5A0(Node_140D2D5A0* pThis, int nA, int nB, int nC, int nD)
{
    int nResult = sub_0000000140D101A0(pThis, nA, nB, nC, nD);
    if (nResult)
        return nResult;
    for (int i = 0; i < pThis->nChildCount; ++i)
        pThis->apChildren[i]->Notify(nA, nB, nC, nD);
    return 0;
}
