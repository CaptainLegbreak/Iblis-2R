bool sub_00000001413157B0(void* pObject);   // 0x00000001413157B0
struct sub_0000000141318290_Object { char pad[0x14]; int nState; void* pChild; };

// 0x0000000141318290
int sub_0000000141318290(sub_0000000141318290_Object* pObject)
{
    if (pObject->nState < 0)
        return sub_00000001413157B0(pObject->pChild) ? 0 : -1;
    return 0;
}
