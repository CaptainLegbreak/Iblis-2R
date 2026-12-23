struct sub_00000001410151B0_Settings { float aValues[4]; };
extern sub_00000001410151B0_Settings g_0000000141EBB198;   // 0x0000000141EBB198
struct sub_00000001410151B0_Data { char pad[0x70]; sub_00000001410151B0_Settings* pSettings; };
struct sub_00000001410151B0_Object { void* pVTable; sub_00000001410151B0_Data* pData; };

// 0x00000001410151B0
float sub_00000001410151B0(sub_00000001410151B0_Object* pObject)
{
    if (!pObject)
        return 0.0f;
    sub_00000001410151B0_Settings* pSettings = pObject->pData->pSettings;
    if (!pSettings)
        pSettings = &g_0000000141EBB198;
    return pSettings->aValues[0xC / 4];
}
