// 0x00000001414E1FA4
void** sub_00000001414E1FA4(void** p, void* p2, const unsigned int* pDesc, void** pOut)
{
    *pOut = *p;
    if (*(const unsigned char*)pDesc & 1)
        *pOut = *(void**)((char*)*p + pDesc[5]);
    return pOut;
}
