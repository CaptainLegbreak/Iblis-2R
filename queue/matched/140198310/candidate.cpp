struct sub_00000001401B0790_Object { char pad[0x6A0]; bool bEnabled; char pad6A1[3]; int nLevel; };
bool sub_00000001401D87B0(sub_00000001401B0790_Object* pObj); // 0x00000001401D87B0

// 0x0000000140198310
bool sub_0000000140198310(sub_00000001401B0790_Object* pObj)
{
    return pObj->bEnabled && pObj->nLevel > 4 && !sub_00000001401D87B0(pObj);
}
