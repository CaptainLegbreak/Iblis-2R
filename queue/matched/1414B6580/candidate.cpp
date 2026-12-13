struct Buffer_4B6580
{
    char pad0[0x30];
    char* pBegin;
    char* pEnd;
};

void* sub_00000001414B5900(void* pOut, void* a, void* b, char* pData, long long nSize);   // 0x00000001414B5900

// 0x00000001414B6580
void* sub_00000001414B6580(Buffer_4B6580* pBuffer, void* pOut, void* a, void* b)
{
    sub_00000001414B5900(pOut, a, b, pBuffer->pBegin, pBuffer->pEnd - pBuffer->pBegin);
    return pOut;
}
