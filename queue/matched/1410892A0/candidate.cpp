void sub_0000000141084E80(void* pOwner, void* pPart10, void* pPart38, void* pPart60, bool bFlag, void* pPart90);   // 0x0000000141084E80

struct sub_00000001410892A0_Object
{
    void* pUnknown00;
    void* pOwner;
    unsigned char aPart10[0x28];
    unsigned char aPart38[0x28];
    unsigned char aPart60[0x28];
    bool bFlag;
    unsigned char aPad89[7];
    unsigned char aPart90[8];
};

// 0x00000001410892A0
void sub_00000001410892A0(sub_00000001410892A0_Object* pObject)
{
    sub_0000000141084E80(pObject->pOwner, pObject->aPart10, pObject->aPart38, pObject->aPart60, pObject->bFlag, pObject->aPart90);
}
