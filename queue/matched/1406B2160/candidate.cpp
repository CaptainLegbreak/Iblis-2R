struct Entry_1406B2160
{
    void* pUnused;
    const char* pName;
};
struct Vector_1406B2160
{
    Entry_1406B2160** pData;
    unsigned long long nCount;
};
struct Object_1406B2160
{
    char unk0[0x58];
    Vector_1406B2160 entries;
};
struct Object_1406683D0;
struct OwnedVector_140668310;
Object_1406683D0** sub_0000000140668310(OwnedVector_140668310* p0, Object_1406683D0** p1);   // 0x0000000140668310
// 0x00000001406B2160
void sub_00000001406B2160(void*, Object_1406B2160* pObject)
{
    Vector_1406B2160* pEntries = &pObject->entries;
    Entry_1406B2160** ppEnd = pEntries->pData + pEntries->nCount;
    for (Entry_1406B2160** pp = pEntries->pData; pp != ppEnd; ++pp)
    {
        const char* pLeft = (*pp)->pName;
        const char* pRight = "View";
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
