struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Node_140225060
{
    char unk0x00[0x10];
    Node_140225060* pParent;                // 0x10
};

struct Source_140225060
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
    virtual Node_140225060* GetNode();      // slot 11
};

struct Object_140225060
{
    char unk0x000[0x30];
    Source_140225060* pSource;              // 0x30
    char unk0x038[0x630 - 0x38];
    char nMode;                             // 0x630
};

Node_140225060* sub_00000001402331D0();   // 0x00000001402331D0
// iblis: differs the other unit calls it for its side effects only; here its returned node is compared
void* sub_00000001401F4C70(Object_140225060* pObject, void* pOut);   // 0x00000001401F4C70

// Writes the object's text into pOut, or an empty string when the object is in mode 1 and the
// node from sub_1402331D0 is among its source node's ancestors.
// 0x0000000140225060
void* sub_0000000140225060(Object_140225060* pObject, void* pOut)
{
    if (pObject->nMode == 1)
    {
        Source_140225060* pSource = pObject->pSource;
        if (pSource)
        {
            Node_140225060* pTarget = sub_00000001402331D0();
            for (Node_140225060* pNode = pSource->GetNode(); pNode; pNode = pNode->pParent)
            {
                if (pNode == pTarget)
                {
                    sub_000000014005CDA0((String_140035890*)pOut, (const char*)g_00000001415F6C40, 0);
                    return pOut;
                }
            }
        }
    }
    sub_00000001401F4C70(pObject, pOut);
    return pOut;
}
