void* sub_000000014131BF80(void* pObject);   // 0x000000014131BF80
void sub_000000014131BD80(void* pOwner, void* pObject);   // 0x000000014131BD80

// 0x000000014131C540
void sub_000000014131C540(void* pObject)
{
    void* pOwner = sub_000000014131BF80(pObject);
    sub_000000014131BD80(pOwner, pObject);
}
