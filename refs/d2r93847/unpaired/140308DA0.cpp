// From Iblis-Codex's DATATBLS_GetUnitTypeAndClassDebugName (1.14d 0x00611E80). D2R passes the data set
// through to each getter, takes the buffer length last, and formats with bounded printf calls.
void DATATBLS_GetPlayerClassDebugName(unsigned char nDataFlag, char* szBuffer, int nLength, int nClassId);   // 0x000000014030E610
void DATATBLS_GetMonsterDebugName(unsigned char nDataFlag, char* szBuffer, int nLength, int nMonsterId);     // 0x000000014030E510
void DATATBLS_GetObjectDebugName(unsigned char nDataFlag, char* szBuffer, int nLength, int nObjectId);       // 0x000000014030E590
void DATATBLS_GetItemDebugName(unsigned char nDataFlag, char* szBuffer, int nLength, int nItemId);           // 0x000000014030E480
void sub_0000000141227840(char* szDest, unsigned long long nCount, const char* szSource);   // 0x0000000141227840
int sub_0000000140080DA0(char* szDest, unsigned long long nCount, const char* szFormat, ...);   // 0x0000000140080DA0

// 0x0000000140308DA0
char* DATATBLS_GetUnitTypeAndClassDebugName(unsigned char nDataFlag, int nUnitType, short nClassId, char* szBuffer, int nLength)
{
    szBuffer[0] = 0;
    switch (nUnitType)
    {
    case 0:
        DATATBLS_GetPlayerClassDebugName(nDataFlag, szBuffer, nLength, nClassId);
        break;
    case 1:
        DATATBLS_GetMonsterDebugName(nDataFlag, szBuffer, nLength, nClassId);
        break;
    case 2:
        DATATBLS_GetObjectDebugName(nDataFlag, szBuffer, nLength, nClassId);
        break;
    case 3:
        if (nLength > 0)
        {
            sub_0000000140080DA0(szBuffer, nLength, "missile %d", nClassId);
        }
        break;
    case 4:
        DATATBLS_GetItemDebugName(nDataFlag, szBuffer, nLength, nClassId);
        break;
    default:
        sub_0000000141227840(szBuffer, nLength, "Invalid Unit Type");
        break;
    }

    return szBuffer;
}
