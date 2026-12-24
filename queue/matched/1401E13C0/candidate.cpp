struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Node_1401E13C0
{
    char unk0x00[0x10];
    Node_1401E13C0* pParent;                // 0x10
};

struct Source_1401E13C0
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
    virtual Node_1401E13C0* GetNode();      // slot 11
};

struct Object_1401E13C0
{
    char unk0x000[0x30];
    Source_1401E13C0* pSource;              // 0x30
    char unk0x038[0x630 - 0x38];
    char nMode;                             // 0x630
};

Node_1401E13C0* sub_00000001401EEAB0();   // 0x00000001401EEAB0
// iblis: differs the other unit calls it for its side effects only; here its returned node is compared
void* sub_00000001401B24A0(Object_1401E13C0* pObject, void* pOut);   // 0x00000001401B24A0

// Writes the object's text into pOut, or an empty string when the object is in mode 1 and the
// node from sub_1401EEAB0 is among its source node's ancestors.
// 0x00000001401E13C0
void* sub_00000001401E13C0(Object_1401E13C0* pObject, void* pOut)
{
    if (pObject->nMode == 1)
    {
        Source_1401E13C0* pSource = pObject->pSource;
        if (pSource)
        {
            Node_1401E13C0* pTarget = sub_00000001401EEAB0();
            for (Node_1401E13C0* pNode = pSource->GetNode(); pNode; pNode = pNode->pParent)
            {
                if (pNode == pTarget)
                {
                    sub_000000014005CDB0((String_1400357E0*)pOut, "", 0);
                    return pOut;
                }
            }
        }
    }
    sub_00000001401B24A0(pObject, pOut);
    return pOut;
}
