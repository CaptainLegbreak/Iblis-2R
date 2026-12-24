int sub_0000000140AA6400(void* a1, const char* pszText, void* a3);   // 0x0000000140AA6400

struct Object_140AA8CD0
{
    char pad00[0x88];
    void* pTable;                           // 0x88
};

// True when the key is found in the table, first without and then with flag 0x10000.
// 0x0000000140AA8CD0
int sub_0000000140AA8CD0(Object_140AA8CD0* pObject, void** ppKey)
{
    int nResult = sub_0000000140AA6400(pObject->pTable, (const char*)(*ppKey), 0);
    if (!nResult)
    {
        nResult = sub_0000000140AA6400(pObject->pTable, (const char*)(*ppKey), (void*)0x10000);
    }

    return nResult != 0;
}
