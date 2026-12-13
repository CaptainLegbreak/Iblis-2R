struct sub_00000001401F2EB0_Object { char pad[0x6A0]; bool bEnabled; char pad6A1[3]; int nLevel; };
bool sub_000000014021BED0(sub_00000001401F2EB0_Object* pObj); // 0x000000014021BED0

// 0x00000001401DAD80
bool sub_00000001401DAD80(sub_00000001401F2EB0_Object* pObj)
{
    return pObj->bEnabled && pObj->nLevel > 4 && !sub_000000014021BED0(pObj);
}
