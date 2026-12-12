struct sub_0000000140358FF0_Body
{
    unsigned char aData[0x38];
};

struct sub_0000000140358FF0_Object
{
    const void* pVTable;
    sub_0000000140358FF0_Body body;
};

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141732448[];   // 0x0000000141732448

// 0x0000000140358FF0
sub_0000000140358FF0_Object* sub_0000000140358FF0(const sub_0000000140358FF0_Object* pSource, sub_0000000140358FF0_Object* pTarget)
{
    pTarget->pVTable = g_0000000141717548;
    pTarget->body = pSource->body;
    pTarget->pVTable = g_0000000141732448;
    return pTarget;
}
