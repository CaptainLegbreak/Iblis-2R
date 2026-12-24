struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern const char g_00000001416EBBE8[];   // 0x00000001416EBBE8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct IMessage1411E5FD0
{
    virtual void DeletingDestructor(int nFlags);
};
struct Message1411E5FD0
{
    const void* volatile pVTable;
    char tMetadata[0x8];
    unsigned int nHasBits;
    char _unk0x14[0x4];
    IMessage1411E5FD0* pFirst;
    IMessage1411E5FD0* pSecond;
    char tFields[0x8];
};
extern Message1411E5FD0* SetAttributeRequest_default_instance_;   // 0x0000000141D20AF0

// Destructor: the default instance keeps its sub-messages; any other deletes them. Then the base members.
// 0x0000000141161790
void sub_0000000141161790(Message1411E5FD0* pMessage)
{
    if (pMessage == SetAttributeRequest_default_instance_)
    {
        pMessage->pVTable = g_00000001416EBBE8;
    }
    else
    {
        pMessage->pVTable = g_00000001416EBBE8;
        if (pMessage->pFirst)
        {
            pMessage->pFirst->DeletingDestructor(1);
        }
        if (pMessage->pSecond)
        {
            pMessage->pSecond->DeletingDestructor(1);
        }
    }
    sub_00000001406B4820((Array_1406B4820*)pMessage->tFields);
    sub_0000000140A02FE0(pMessage->tMetadata);
    pMessage->pVTable = g_000000014167F0C8;
}
