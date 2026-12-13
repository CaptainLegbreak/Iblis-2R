int sub_0000000140B202D0(void* pTable, void* pKey, unsigned int nFlags);   // 0x0000000140B202D0

struct Object_140B22BA0
{
    char pad00[0x88];
    void* pTable;                           // 0x88
};

// True when the key is found in the table, first without and then with flag 0x10000.
// 0x0000000140B22BA0
int sub_0000000140B22BA0(Object_140B22BA0* pObject, void** ppKey)
{
    int nResult = sub_0000000140B202D0(pObject->pTable, *ppKey, 0);
    if (!nResult)
    {
        nResult = sub_0000000140B202D0(pObject->pTable, *ppKey, 0x10000);
    }

    return nResult != 0;
}
