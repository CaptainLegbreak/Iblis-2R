// Drops one reference and destroys the object when none are left.

struct Object_140A71F30
{
    int nRefCount;                  // +0x00
};

Object_140A71F30* sub_0000000140A71F30(Object_140A71F30* pThis);   // 0x0000000140A71F30

// 0x0000000140A71FA0
void sub_0000000140A71FA0(Object_140A71F30* pObject)
{
    if (--pObject->nRefCount == 0)
    {
        sub_0000000140A71F30(pObject);
    }
}
