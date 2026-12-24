struct SharedPtr_1404D9940;
void sub_00000001404D9940(SharedPtr_1404D9940* pFirst, SharedPtr_1404D9940* pLast);   // 0x00000001404D9940
struct sub_000000014050BBF0_Vector { char pad[0x38]; void* pFirst; void* pLast; };

// 0x000000014050BBF0
void sub_000000014050BBF0(sub_000000014050BBF0_Vector* pVector)
{
    sub_00000001404D9940((SharedPtr_1404D9940*)pVector->pFirst, (SharedPtr_1404D9940*)pVector->pLast);
    pVector->pLast = pVector->pFirst;
}
