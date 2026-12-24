struct Node_A4BAC0
{
    int nType;
    int nSize;
    void* pData;
};

struct Arena_1409C7D30
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

// 0x00000001409D8DD0
void sub_00000001409D8DD0(char* pThis, void* pData)
{
    Node_A4BAC0* pNode = ((Node_A4BAC0*)((Arena_1409C7D30*)(pThis + 0x40))->Allocate(0x10, 8));
    pNode->nType = 0xF;
    pNode->nSize = 0x10;
    pNode->pData = pData;
}
