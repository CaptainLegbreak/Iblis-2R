// Runs 0x141382A40 with the id on the first call (state 0 becomes 2), and again while the state is 2 and
// the flag at +0x403E0 is clear.

struct sub_0000000140641310_Object
{
    char _unk0x00000[0x20038];
    int nState;                                      // +0x20038
    char _unk0x2003C[0x203A4];
    bool bFlag;                                      // +0x403E0
};

void sub_0000000141382A40(unsigned short nId);   // 0x0000000141382A40

// 0x0000000140641310
void sub_0000000140641310(sub_0000000140641310_Object* pObject, unsigned short nId)
{
    if (pObject->nState)
    {
        if (!pObject->bFlag && pObject->nState == 2)
        {
            sub_0000000141382A40(nId);
        }
    }
    else
    {
        pObject->nState = 2;
        sub_0000000141382A40(nId);
    }
}
