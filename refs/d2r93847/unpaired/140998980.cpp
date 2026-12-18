// Looks up an entry through 0x1409973E0 and returns the pointer held by the iterator it fills.

struct sub_0000000140998980_Iterator
{
    void* pEntry;                                    // +0x00
};

sub_0000000140998980_Iterator* sub_00000001409973E0(void* pContainer, sub_0000000140998980_Iterator* pResult, void* pKey, unsigned short nIndex);   // 0x00000001409973E0

// 0x0000000140998980
void* sub_0000000140998980(void* pContainer, void* pKey, unsigned short nIndex)
{
    sub_0000000140998980_Iterator tIterator;
    return sub_00000001409973E0(pContainer, &tIterator, pKey, nIndex)->pEntry;
}
