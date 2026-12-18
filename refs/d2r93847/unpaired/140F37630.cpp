// D2Render model assets: runs 0x140141A80 with the object and the second argument's member at +0x08, and returns
// the object.

struct sub_0000000140F37630_Source
{
    char _unk0x00[0x08];
    char tMember;                                    // +0x08
};

void sub_0000000140141A80(void* pObject, void* pMember);   // 0x0000000140141A80

// 0x0000000140F37630
void* sub_0000000140F37630(void* pObject, sub_0000000140F37630_Source* pSource)
{
    sub_0000000140141A80(pObject, &pSource->tMember);
    return pObject;
}
