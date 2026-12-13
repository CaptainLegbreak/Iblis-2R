void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs the callee frees the block passed in rcx; most verified units declare it with one pointer argument

struct sub_0000000140E41670_Object
{
    char aUnk000[0x3C8];
    void** ppFirst;    // 0x3C8
    char aUnk3D0[0x30];
    void** ppSecond;   // 0x400
};

// 0x0000000140E41670
void sub_0000000140E41670(sub_0000000140E41670_Object* pObject)
{
    if (pObject->ppFirst)
        sub_000000014157AA04(pObject->ppFirst[-1]);
    pObject->ppFirst = nullptr;
    if (pObject->ppSecond)
        sub_000000014157AA04(pObject->ppSecond[-1]);
    pObject->ppSecond = nullptr;
}
