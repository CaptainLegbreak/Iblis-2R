struct Entry_140646600
{
    void* pUnused;
    const char* pName;
};
struct Vector_140646600
{
    Entry_140646600** pData;
    unsigned long long nCount;
};
struct Object_140646600
{
    char unk0[0x58];
    Vector_140646600 entries;
};
struct Object_1405F8A90;
struct OwnedVector_1405F89D0;
Object_1405F8A90** sub_00000001405F89D0(OwnedVector_1405F89D0* p0, Object_1405F8A90** p1);   // 0x00000001405F89D0
// 0x0000000140646600
void sub_0000000140646600(void*, Object_140646600* pObject)
{
    Vector_140646600* pEntries = &pObject->entries;
    Entry_140646600** ppEnd = pEntries->pData + pEntries->nCount;
    for (Entry_140646600** pp = pEntries->pData; pp != ppEnd; ++pp)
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
            sub_00000001405F89D0((OwnedVector_1405F89D0*)pEntries, (Object_1405F8A90**)pp);
            return;
        }
    }
}
