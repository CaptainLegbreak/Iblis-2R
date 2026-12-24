struct Source_00000001410C34C0
{
    virtual void Slot0();
    virtual void Read(int* pCount, void* pBuffer);
};
struct Object_00000001410C34C0 { unsigned long long nTagged; char pad8[0x48]; char aBuffer[8]; };

// 0x00000001410C34C0
int sub_00000001410C34C0(Object_00000001410C34C0* pObject)
{
    if (*(const unsigned char*)pObject & 1)
    {
        if (!(pObject->nTagged & ~1ull))
            return 0;
    }
    Source_00000001410C34C0* pSource = (*(const unsigned char*)pObject & 1)
        ? (Source_00000001410C34C0*)(pObject->nTagged & ~1ull) : (Source_00000001410C34C0*)pObject;
    int nCount = 0;
    pSource->Read(&nCount, pObject->aBuffer);
    return 0;
}
