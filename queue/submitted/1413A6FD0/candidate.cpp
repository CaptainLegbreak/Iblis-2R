bool sub_00000001413A44F0(void* pObject);   // 0x00000001413A44F0
struct sub_00000001413A6FD0_Object { char pad[0x14]; int nState; void* pChild; };

// 0x00000001413A6FD0
int sub_00000001413A6FD0(sub_00000001413A6FD0_Object* pObject)
{
    if (pObject->nState < 0)
        return sub_00000001413A44F0(pObject->pChild) ? 0 : -1;
    return 0;
}
