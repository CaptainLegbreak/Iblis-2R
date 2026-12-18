// Moves the pair at +0x78 out through Init (0x140AA3BE0) and clears it; returns the object. Written from the
// disassembly as a plain function.

struct sub_0000000140AB2430_Object
{
    void Init(void* pPair);   // 0x0000000140AA3BE0
// iblis: differs the argument is the address of the pair at +0x78 here (lea rdx,[rcx+0x78])

    char _unk0x00[0x78];
    void* p78;                                       // +0x78
    void* p80;                                       // +0x80
};



// 0x0000000140AB2430
sub_0000000140AB2430_Object* sub_0000000140AB2430(sub_0000000140AB2430_Object* pObject)
{
    pObject->Init(&pObject->p78);
    pObject->p78 = nullptr;
    pObject->p80 = nullptr;
    return pObject;
}
