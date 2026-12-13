struct Buffer_14134F860 { char* pData; unsigned long long nSize; };
struct Obj_14134F860 { char pad[0xC0]; Buffer_14134F860 tBuffer; };
void sub_000000014024D890(Buffer_14134F860* pBuffer, char* pWhere, const char* pBegin, const char* pEnd); // 0x000000014024D890

// 0x000000014134F860
int sub_000000014134F860(Obj_14134F860* pObj, const char* pData, unsigned long long nSize)
{
    Buffer_14134F860* pBuffer = &pObj->tBuffer;
    sub_000000014024D890(pBuffer, pBuffer->pData + pBuffer->nSize, pData, pData + nSize);
    return 0;
}
