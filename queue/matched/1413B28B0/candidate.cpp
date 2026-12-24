extern void* g_0000000141667358[];   // 0x0000000141667358
void sub_0000000140752EC0(void* pMemory, unsigned long long nSize);   // 0x0000000140752EC0
struct String_1413B28B0
{
    union { char aBuffer[16]; char* pData; };
    unsigned long long nSize;
    unsigned long long nCapacity;
    ~String_1413B28B0()
    {
        if (nCapacity >= 0x10)
            sub_0000000140752EC0(pData, nCapacity + 1);
        nSize = 0;
        nCapacity = 0xF;
        aBuffer[0] = 0;
    }
};
struct Object_1413B28B0 { void** pVtbl; void* p8; String_1413B28B0 tName; };
// 0x00000001413B28B0
void sub_00000001413B28B0(Object_1413B28B0* pObject)
{
    pObject->tName.~String_1413B28B0();
    pObject->pVtbl = g_0000000141667358;
}
