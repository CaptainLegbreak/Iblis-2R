struct sub_0000000140A57A30_Element
{
    float aValues[12];
};

void* sub_0000000140A3AA20(void* pBuffer, unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20

// 0x0000000140A57A30
void* sub_0000000140A57A30(void* pBuffer, const sub_0000000140A57A30_Element* pElements, unsigned int nCount)
{
    sub_0000000140A57A30_Element* pCopy = static_cast<sub_0000000140A57A30_Element*>(sub_0000000140A3AA20(pBuffer, nCount * sizeof(sub_0000000140A57A30_Element), 8));
    for (unsigned int i = 0; i < nCount; ++i)
    {
        pCopy[i] = pElements[i];
    }
    return pCopy;
}
