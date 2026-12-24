void sub_00000001414E8158(void* pMemory);   // 0x00000001414E8158
// iblis: differs the callee frees the block passed in rcx; most verified units declare it with one pointer argument

struct sub_0000000140DBD3A0_Object
{
    char aUnk000[0x3C8];
    void** ppFirst;    // 0x3C8
    char aUnk3D0[0x30];
    void** ppSecond;   // 0x400
};

// 0x0000000140DBD3A0
void sub_0000000140DBD3A0(sub_0000000140DBD3A0_Object* pObject)
{
    if (pObject->ppFirst)
        sub_00000001414E8158(pObject->ppFirst[-1]);
    pObject->ppFirst = nullptr;
    if (pObject->ppSecond)
        sub_00000001414E8158(pObject->ppSecond[-1]);
    pObject->ppSecond = nullptr;
}
