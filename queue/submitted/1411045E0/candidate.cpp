struct Info_00000001411045E0 { char pad0[8]; int nValue; };
struct Config_00000001411045E0 { char pad0[0x148]; Info_00000001411045E0* pInfo; };
struct Owner_00000001411045E0 { char pad0[0xB8]; Config_00000001411045E0* pConfig; };
struct Object_00000001411045E0 { void* pVtable; Owner_00000001411045E0* pOwner; char pad10[0x18]; char aMember[8]; };
void sub_00000001411060E0(Object_00000001411045E0* pObject, int nValue);   // 0x00000001411060E0
void sub_0000000141106420(Object_00000001411045E0* pObject);   // 0x0000000141106420
void sub_00000001410F41A0(void* pMember);   // 0x00000001410F41A0
// iblis: differs this tail call sets only rcx; the other argument registers are left from the previous call

// 0x00000001411045E0
void sub_00000001411045E0(Object_00000001411045E0* pObject)
{
    sub_00000001411060E0(pObject, pObject->pOwner->pConfig->pInfo->nValue);
    sub_0000000141106420(pObject);
    sub_00000001410F41A0(pObject->aMember);
}
