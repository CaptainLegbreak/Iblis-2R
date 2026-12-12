void sub_000000014088BA30(void* pObj, int nFlags);   // 0x000000014088BA30

// 0x000000014088AD40
void sub_000000014088AD40(void** ppObj)
{
    void* pObj = *ppObj;
    if (pObj)
        sub_000000014088BA30(pObj, 1);
}
