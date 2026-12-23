struct Object_88BA30;
Object_88BA30*sub_000000014088BA30(Object_88BA30*p,unsigned int flags);   // 0x000000014088BA30

// 0x000000014088AD40
void sub_000000014088AD40(void** ppObj)
{
    void* pObj = *ppObj;
    if (pObj)
        sub_000000014088BA30((Object_88BA30*)pObj, 1);
}
