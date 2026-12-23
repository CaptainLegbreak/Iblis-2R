extern void* g_0000000141754148[];   // 0x0000000141754148
// iblis: differs legacy source spelling; ABI-identical to the verified type
void sub_00000001407C3A90(void* pMemory, unsigned long long nSize);   // 0x00000001407C3A90
struct String_141440EF0
{
    union { char aBuffer[16]; char* pData; };
    unsigned long long nSize;
    unsigned long long nCapacity;
    ~String_141440EF0()
    {
        if (nCapacity >= 0x10)
            sub_00000001407C3A90(pData, nCapacity + 1);
        nSize = 0;
        nCapacity = 0xF;
        aBuffer[0] = 0;
    }
};
struct Object_141440EF0 { void** pVtbl; void* p8; String_141440EF0 tName; };
// 0x0000000141440EF0
void sub_0000000141440EF0(Object_141440EF0* pObject)
{
    pObject->tName.~String_141440EF0();
    pObject->pVtbl = g_0000000141754148;
}
