struct ByteVector_140104BA0 { char* pData; unsigned long long nSize; };
struct Obj_14134F860 { char pad[0xC0]; ByteVector_140104BA0 tBuffer; };
unsigned char* sub_000000014024D890(ByteVector_140104BA0* pVector, unsigned char* pWhere, const unsigned char* pFirst, const unsigned char* pLast);   // 0x000000014024D890

// 0x000000014134F860
int sub_000000014134F860(Obj_14134F860* pObj, const char* pData, unsigned long long nSize)
{
    ByteVector_140104BA0* pBuffer = &pObj->tBuffer;
    sub_000000014024D890(pBuffer, (unsigned char*)(pBuffer->pData + pBuffer->nSize), (const unsigned char*)pData, (const unsigned char*)(pData + nSize));
    return 0;
}
