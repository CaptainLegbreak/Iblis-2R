struct sub_0000000141015180_Settings { float aValues[4]; };
extern sub_0000000141015180_Settings g_0000000141EBB198;   // 0x0000000141EBB198
struct sub_0000000141015180_Data { char pad[0x70]; sub_0000000141015180_Settings* pSettings; };
struct sub_0000000141015180_Object { void* pVTable; sub_0000000141015180_Data* pData; };

// 0x0000000141015180
float sub_0000000141015180(sub_0000000141015180_Object* pObject)
{
    if (!pObject)
        return 0.0f;
    sub_0000000141015180_Settings* pSettings = pObject->pData->pSettings;
    if (!pSettings)
        pSettings = &g_0000000141EBB198;
    return pSettings->aValues[8 / 4];
}
