struct ByteVector_1400E84F0 { char* pData; unsigned long long nSize; };
struct Obj_1412CE430 { char pad[0xC0]; ByteVector_1400E84F0 tBuffer; };
unsigned char* sub_0000000140208540(ByteVector_1400E84F0* pVector, unsigned char* pWhere, const unsigned char* pFirst, const unsigned char* pLast);   // 0x0000000140208540

// 0x00000001412CE430
int sub_00000001412CE430(Obj_1412CE430* pObj, const char* pData, unsigned long long nSize)
{
    ByteVector_1400E84F0* pBuffer = &pObj->tBuffer;
    sub_0000000140208540(pBuffer, (unsigned char*)(pBuffer->pData + pBuffer->nSize), (const unsigned char*)pData, (const unsigned char*)(pData + nSize));
    return 0;
}
