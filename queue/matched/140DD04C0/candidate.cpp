struct D2ObjectStrc
{
    char pad0x0000[0x400];
    void* pData;                            // 0x400
    char pad0x0408[0x4420];
    void* pTarget;                          // 0x4828
};

void sub_0000000140DBCBE0(void* pTarget, void* pData, int nBytes);   // 0x0000000140DBCBE0

// 0x0000000140DD04C0
void sub_0000000140DD04C0(D2ObjectStrc* pObject, int nCount)
{
    sub_0000000140DBCBE0(pObject->pTarget, pObject->pData, nCount * 8);
}
