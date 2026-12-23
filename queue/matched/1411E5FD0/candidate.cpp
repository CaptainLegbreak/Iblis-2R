struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern const char g_00000001417D9B70[];   // 0x00000001417D9B70
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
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
extern Message1411E5FD0* SetAttributeRequest_default_instance_;   // 0x0000000141E0FDB0

// Destructor: the default instance keeps its sub-messages; any other deletes them. Then the base members.
// 0x00000001411E5FD0
void sub_00000001411E5FD0(Message1411E5FD0* pMessage)
{
    if (pMessage == SetAttributeRequest_default_instance_)
    {
        pMessage->pVTable = g_00000001417D9B70;
    }
    else
    {
        pMessage->pVTable = g_00000001417D9B70;
        if (pMessage->pFirst)
        {
            pMessage->pFirst->DeletingDestructor(1);
        }
        if (pMessage->pSecond)
        {
            pMessage->pSecond->DeletingDestructor(1);
        }
    }
    sub_0000000140724520((Array_140724520*)pMessage->tFields);
    sub_0000000140A7CCF0(pMessage->tMetadata);
    pMessage->pVTable = g_000000014176C5F0;
}
