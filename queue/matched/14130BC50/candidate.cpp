// Inserts a key into the container at +0x20; the result returned through the hidden pointer is discarded.
struct Result14130BC50
{
    void* pNode;
    void* pUnk8;
    bool bInserted;
};

Result14130BC50* sub_0000000141313A70(void* pContainer, Result14130BC50* pResult, void** ppKey);   // 0x0000000141313A70

// 0x000000014130BC50
void sub_000000014130BC50(char* pThis, void* pKey)
{
    Result14130BC50 result;
    void* pLocalKey = pKey;
    sub_0000000141313A70(pThis + 0x20, &result, &pLocalKey);
}
