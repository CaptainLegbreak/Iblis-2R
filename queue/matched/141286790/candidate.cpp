// Inserts a key into the container at +0x20; the result returned through the hidden pointer is discarded.
struct Result141286790
{
    void* pNode;
    void* pUnk8;
    bool bInserted;
};

Result141286790* sub_000000014128D4E0(void* pContainer, Result141286790* pResult, void** ppKey);   // 0x000000014128D4E0

// 0x0000000141286790
void sub_0000000141286790(char* pThis, void* pKey)
{
    Result141286790 result;
    void* pLocalKey = pKey;
    sub_000000014128D4E0(pThis + 0x20, &result, &pLocalKey);
}
