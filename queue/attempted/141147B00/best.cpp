struct Source_0000000141147B00
{
    virtual void Slot0();
    virtual void Read(int* pCount, void* pBuffer);
};
struct Object_0000000141147B00 { unsigned long long nTagged; char pad8[0x48]; char aBuffer[8]; };

// 0x0000000141147B00
int sub_0000000141147B00(Object_0000000141147B00* pObject)
{
    if (*(const unsigned char*)pObject & 1)
    {
        if (!(pObject->nTagged & ~1ull))
            return 0;
    }
    Source_0000000141147B00* pSource = (*(const unsigned char*)pObject & 1)
        ? (Source_0000000141147B00*)(pObject->nTagged & ~1ull) : (Source_0000000141147B00*)pObject;
    int nCount = 0;
    pSource->Read(&nCount, pObject->aBuffer);
    return 0;
}
