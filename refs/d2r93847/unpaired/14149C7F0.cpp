// Runs 0x14149C810 on the object, then 0x143E2B83E (tail call).

void sub_000000014149C810(void* pObject);   // 0x000000014149C810
void sub_0000000143E2B83E(void* pObject);   // 0x0000000143E2B83E

// 0x000000014149C7F0
void sub_000000014149C7F0(void* pObject)
{
    sub_000000014149C810(pObject);
    sub_0000000143E2B83E(pObject);
}
