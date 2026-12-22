struct Entry_1406B5DB0
{
    void* pUnused;
    const char* pName;
};
struct Vector_1406B5DB0
{
    Entry_1406B5DB0** pData;
    unsigned long long nCount;
};
struct Object_1406B5DB0
{
    char unk0[0x58];
    Vector_1406B5DB0 entries;
};
struct Object_1406683D0;
struct OwnedVector_140668310;
Object_1406683D0** sub_0000000140668310(OwnedVector_140668310* p0, Object_1406683D0** p1);   // 0x0000000140668310
// 0x00000001406B5DB0
void sub_00000001406B5DB0(void*, Object_1406B5DB0* pObject)
{
    Vector_1406B5DB0* pEntries = &pObject->entries;
    Entry_1406B5DB0** ppEnd = pEntries->pData + pEntries->nCount;
    for (Entry_1406B5DB0** pp = pEntries->pData; pp != ppEnd; ++pp)
    {
        const char* pLeft = (*pp)->pName;
        const char* pRight = "Indicator";
        unsigned int nLeft = (unsigned char)*pLeft++;
        unsigned int& nRight = *(unsigned int*)&pObject; nRight = (unsigned char)*pRight++;
        while (nLeft)
        {
            if (nLeft != nRight)
                break;
            nLeft = (unsigned char)*pLeft++;
            nRight = (unsigned char)*pRight++;
        }
        if (nLeft == nRight)
        {
            sub_0000000140668310((OwnedVector_140668310*)pEntries, (Object_1406683D0**)pp);
            return;
        }
    }
}
