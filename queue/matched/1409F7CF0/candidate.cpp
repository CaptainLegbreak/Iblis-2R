// A pointer into a buffer: the base passed in plus the 32-bit offset the object keeps at +0x30.

struct sub_00000001409F7CF0_Object
{
    char unk0x00[0x30];
    int nOffset;                    // +0x30
};

// 0x00000001409F7CF0
char* sub_00000001409F7CF0(sub_00000001409F7CF0_Object* pObject, char* pBase)
{
    return pBase + pObject->nOffset;
}
