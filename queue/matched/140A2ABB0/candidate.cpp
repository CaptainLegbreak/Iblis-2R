struct sub_0000000140A2ABB0_Info { char pad[0xF8]; int nStride; };
struct sub_0000000140A2ABB0_Table { char pad[8]; sub_0000000140A2ABB0_Info* pInfo; char pad2[0x10]; char* pBase; char pad3[0x10]; int* pOffsets; };
struct sub_0000000140A2ABB0_Ptr { char* p; };

// 0x0000000140A2ABB0
sub_0000000140A2ABB0_Ptr* sub_0000000140A2ABB0(void* pThis, sub_0000000140A2ABB0_Ptr* pOut, sub_0000000140A2ABB0_Table* pTable, unsigned int nIndex, int nAdd)
{
    pOut->p = pTable->pBase + (unsigned int)((pTable->pOffsets[nIndex] + nAdd) * pTable->pInfo->nStride);
    return pOut;
}
