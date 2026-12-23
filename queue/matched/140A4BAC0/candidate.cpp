struct Node_A4BAC0
{
    int nType;
    int nSize;
    void* pData;
};

struct Arena_140A3AA20
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
};

// 0x0000000140A4BAC0
void sub_0000000140A4BAC0(char* pThis, void* pData)
{
    Node_A4BAC0* pNode = ((Node_A4BAC0*)((Arena_140A3AA20*)(pThis + 0x40))->Allocate(0x10, 8));
    pNode->nType = 0xF;
    pNode->nSize = 0x10;
    pNode->pData = pData;
}
