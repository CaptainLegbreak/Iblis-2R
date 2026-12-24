struct sub_00000001409E4D40_Element
{
    float aValues[12];
};

struct Arena_1409C7D30
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

// 0x00000001409E4D40
void* sub_00000001409E4D40(void* pBuffer, const sub_00000001409E4D40_Element* pElements, unsigned int nCount)
{
    sub_00000001409E4D40_Element* pCopy = static_cast<sub_00000001409E4D40_Element*>(((Arena_1409C7D30*)pBuffer)->Allocate(nCount * sizeof(sub_00000001409E4D40_Element), 8));
    for (unsigned int i = 0; i < nCount; ++i)
    {
        pCopy[i] = pElements[i];
    }
    return pCopy;
}
