struct sub_000000014112EE90_Object
{
    void* pBuffer;                                   // +0x00
    void* pChild;                                    // +0x08
};

void sub_0000000141A675B0(void* pChild);   // 0x0000000141A675B0
void sub_0000000141A64A20(void* pMemory);   // 0x0000000141A64A20

// 0x000000014112EE90
void sub_000000014112EE90(sub_000000014112EE90_Object* pObject)
{
    sub_0000000141A675B0(pObject->pChild);
    sub_0000000141A64A20(pObject->pBuffer);
    sub_0000000141A64A20(pObject);
}
