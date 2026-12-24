// 0x0000000140BD4C30  destroys every 0x38-byte message in the array in place and empties it

extern void* g_00000001416DE220[];   // 0x00000001416DE220
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct Field_140BD4C30
{
    void* unk0x00[6];                       // 0x00
};

void sub_0000000140A02FE0(void* pField);   // 0x0000000140A02FE0

struct Message_140BD4C30
{
    void** volatile pVtbl;                  // 0x00  volatile stands in for the compiler-written vptr store
    Field_140BD4C30 tField;                 // 0x08
};

struct Array_140BD4C30
{
    Message_140BD4C30* pData;               // 0x00
    unsigned __int64 nCount;                // 0x08
};

// 0x0000000140BD4C30
void sub_0000000140BD4C30(Array_140BD4C30* pArray)
{
    Message_140BD4C30* pEnd = pArray->pData + pArray->nCount;
    for (Message_140BD4C30* pMessage = pArray->pData; pMessage != pEnd; ++pMessage)
    {
        pMessage->pVtbl = g_00000001416DE220;
        sub_0000000140A02FE0(&pMessage->tField);
        pMessage->pVtbl = (void**)((char*)g_000000014167F0C8);
    }
    pArray->nCount = 0;
}
