// Releases the two handles at +0x18 and +0x20 (0x140CEDE40) and clears them. Written from the disassembly.

struct sub_0000000140D00880_Object
{
    char _unk0x00[0x18];
    void* p18;                                       // +0x18
    void* p20;                                       // +0x20
};

void sub_0000000140CEDE40(void* pHandle);   // 0x0000000140CEDE40

// 0x0000000140D00880
void sub_0000000140D00880(sub_0000000140D00880_Object* pObject)
{
    if (pObject->p18)
    {
        sub_0000000140CEDE40(pObject->p18);
    }
    if (pObject->p20)
    {
        sub_0000000140CEDE40(pObject->p20);
    }
    pObject->p18 = nullptr;
    pObject->p20 = nullptr;
}
