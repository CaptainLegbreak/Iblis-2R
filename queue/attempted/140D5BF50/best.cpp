struct Data_140D5BF50
{
    char unk0x00[8];
    int nCount;                             // 0x08
};

struct Target_140D5BF50
{
    void* pHandle;                          // 0x00
    char unk0x08[0x18];
    int nValue;                             // 0x20
};

struct Node_140D5BF50
{
    void* pUnk00;                           // 0x00
    Data_140D5BF50* pData;                  // 0x08
    Target_140D5BF50* pTarget;              // 0x10

    bool IsEmpty() const { return pData ? pData->nCount == 0 : true; }
};

int sub_0000000140D7F8F0(void* pHandle, const int* pValue);   // 0x0000000140D7F8F0

struct Owner_140D5BF50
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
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
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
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
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual bool IsApplicable(Node_140D5BF50** ppNode);   // 0x1B0

    bool SetValue(Node_140D5BF50** ppNode, int* pValue);
};

// Passes the value to the node's target and, when it is taken, keeps it there. False for a missing or empty node or
// a failed set; true without setting anything when the owner says the node does not apply.
// 0x0000000140D5BF50
bool Owner_140D5BF50::SetValue(Node_140D5BF50** ppNode, int* pValue)
{
    if (!*ppNode || (*ppNode)->IsEmpty())
        return false;
    Target_140D5BF50* pTarget = (*ppNode)->pTarget;
    if (!pTarget)
        return false;
    if (!IsApplicable(ppNode))
        return true;
    int nResult = sub_0000000140D7F8F0(pTarget->pHandle, pValue);
    if (nResult == 0)
        pTarget->nValue = *pValue;
    return nResult == 0;
}
