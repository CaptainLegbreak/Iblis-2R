void sub_00000001407C3A90(void* pMemory, unsigned long long nSize);   // 0x00000001407C3A90

struct Object_000000014136BDF0
{
    char pad0[0x18];
    union { char aBuffer[16]; char* pBuffer; };
    unsigned long long nSize;
    unsigned long long nCapacity;
};

// 0x000000014136BDF0
void sub_000000014136BDF0(Object_000000014136BDF0* pObject)
{
    if (pObject->nCapacity >= 16)
    {
        sub_00000001407C3A90(pObject->pBuffer, pObject->nCapacity + 1);
    }
    pObject->nSize = 0;
    pObject->nCapacity = 15;
    pObject->aBuffer[0] = 0;
}
