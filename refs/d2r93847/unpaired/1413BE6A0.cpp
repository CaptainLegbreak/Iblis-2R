// Stops the session held at +0x18 (0x1413F6F70): a state of 6 or 7 goes back to 0 and the flag at +0x04 is
// cleared. Written from the disassembly.

struct sub_00000001413BE6A0_Object
{
    int nState;                                      // +0x00
    bool bFlag;                                      // +0x04
    char _unk0x05[0x13];
    void* pSession;                                  // +0x18
};

void sub_00000001413F6F70(void* pSession);   // 0x00000001413F6F70

// 0x00000001413BE6A0
void sub_00000001413BE6A0(sub_00000001413BE6A0_Object* pObject)
{
    if (pObject->pSession)
    {
        sub_00000001413F6F70(pObject->pSession);
        if ((unsigned int)(pObject->nState - 6) <= 1)
            pObject->nState = 0;
        pObject->bFlag = false;
    }
}
