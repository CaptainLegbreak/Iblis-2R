struct sub_0000000140FB47F0Params { float aValues[4]; };
extern sub_0000000140FB47F0Params g_0000000141DCBDC8;   // 0x0000000141DCBDC8
struct sub_0000000140F90EE0_Data { char pad[0x70]; sub_0000000140FB47F0Params* pSettings; };
struct sub_0000000140F90EE0_Object { void* pVTable; sub_0000000140F90EE0_Data* pData; };

// 0x0000000140F90EE0
float sub_0000000140F90EE0(sub_0000000140F90EE0_Object* pObject)
{
    if (!pObject)
        return 0.0f;
    sub_0000000140FB47F0Params* pSettings = pObject->pData->pSettings;
    if (!pSettings)
        pSettings = &g_0000000141DCBDC8;
    return pSettings->aValues[0xC / 4];
}
