struct sub_00000001409B7FA0_Info { char pad[0xF8]; int nStride; };
struct sub_00000001409B7FA0_Table { char pad[8]; sub_00000001409B7FA0_Info* pInfo; char pad2[0x10]; char* pBase; char pad3[0x10]; int* pOffsets; };
struct sub_00000001409B7FA0_Ptr { char* p; };

// 0x00000001409B7FA0
sub_00000001409B7FA0_Ptr* sub_00000001409B7FA0(void* pThis, sub_00000001409B7FA0_Ptr* pOut, sub_00000001409B7FA0_Table* pTable, unsigned int nIndex, int nAdd)
{
    pOut->p = pTable->pBase + (unsigned int)((pTable->pOffsets[nIndex] + nAdd) * pTable->pInfo->nStride);
    return pOut;
}
