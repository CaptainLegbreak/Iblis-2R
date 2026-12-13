// Writes the message's sub-message field and its bool field when each is set, then any unknown fields it carries.
struct Node_000000014120EE60
{
    void* p0;
    void* p8;
};

struct Metadata_000000014120EE60
{
    Node_000000014120EE60* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

struct Message_000000014120EE60;

struct Default_000000014120EE60
{
    char aUnk00[0x18];
    Message_000000014120EE60* pField;   // 0x18
};

struct Message_000000014120EE60
{
    void* pVtbl;
    Metadata_000000014120EE60 tMetadata;   // 0x08
    unsigned int bHasField : 1;   // 0x10
    unsigned int bHasValue : 1;
    unsigned int nUnkBits : 30;
    Message_000000014120EE60* pField;   // 0x18
    bool bValue;   // 0x20

    unsigned char* Serialize(unsigned char* pTarget);
};

extern Default_000000014120EE60* g_0000000141E0FE60;   // 0x0000000141E0FE60

unsigned char* sub_000000014071CC80(int nField, bool bValue, unsigned char* pTarget);   // 0x000000014071CC80
unsigned char* sub_000000014121AE30(void* pUnused, Message_000000014120EE60* pField, unsigned char* pTarget);   // 0x000000014121AE30

// 0x000000014120EE60
unsigned char* Message_000000014120EE60::Serialize(unsigned char* pTarget)
{
    if (bHasField)
    {
        Message_000000014120EE60* pMessage = pField ? pField : g_0000000141E0FE60->pField;
        pTarget = sub_000000014121AE30(this, pMessage, pTarget);
    }
    if (bHasValue)
        pTarget = sub_000000014071CC80(12, bValue, pTarget);
    if (tMetadata.pNode && tMetadata.pNode->p8)
        return tMetadata.Get(pTarget);
    return pTarget;
}
