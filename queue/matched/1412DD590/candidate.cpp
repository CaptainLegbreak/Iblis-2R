void sub_0000000140752EC0(void* pMemory, unsigned long long nSize);   // 0x0000000140752EC0

struct Object_00000001412DD590
{
    char pad0[0x18];
    union { char aBuffer[16]; char* pBuffer; };
    unsigned long long nSize;
    unsigned long long nCapacity;
};

// 0x00000001412DD590
void sub_00000001412DD590(Object_00000001412DD590* pObject)
{
    if (pObject->nCapacity >= 16)
    {
        sub_0000000140752EC0(pObject->pBuffer, pObject->nCapacity + 1);
    }
    pObject->nSize = 0;
    pObject->nCapacity = 15;
    pObject->aBuffer[0] = 0;
}
