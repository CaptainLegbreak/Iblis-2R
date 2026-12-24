struct Entry_1406429A0
{
    void* pUnused;
    const char* pName;
};
struct Vector_1406429A0
{
    Entry_1406429A0** pData;
    unsigned long long nCount;
};
struct Object_1406429A0
{
    char unk0[0x58];
    Vector_1406429A0 entries;
};
struct Object_1405F8A90;
struct OwnedVector_1405F89D0;
Object_1405F8A90** sub_00000001405F89D0(OwnedVector_1405F89D0* p0, Object_1405F8A90** p1);   // 0x00000001405F89D0
// 0x00000001406429A0
void sub_00000001406429A0(void*, Object_1406429A0* pObject)
{
    Vector_1406429A0* pEntries = &pObject->entries;
    Entry_1406429A0** ppEnd = pEntries->pData + pEntries->nCount;
    for (Entry_1406429A0** pp = pEntries->pData; pp != ppEnd; ++pp)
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
            sub_00000001405F89D0((OwnedVector_1405F89D0*)pEntries, (Object_1405F8A90**)pp);
            return;
        }
    }
}
