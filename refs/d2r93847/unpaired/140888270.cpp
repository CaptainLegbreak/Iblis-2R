// Dispatches the message at +0x9B8 when both it (+0x9B8) and its handler (+0xA40) are set.

struct sub_0000000140888270_Object
{
    char _unk0x000[0x9B8];
    void* pMessage;                                  // +0x9B8
    char _unk0x9C0[0x80];
    void* pHandler;                                  // +0xA40
};

void sub_0000000140843D90(void* pMessage);   // 0x0000000140843D90

// 0x0000000140888270
void sub_0000000140888270(sub_0000000140888270_Object* pObject)
{
    if (pObject->pMessage && pObject->pHandler)
    {
        sub_0000000140843D90(&pObject->pMessage);
    }
}
