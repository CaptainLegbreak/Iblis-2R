// D2R port of SpriteCache path building (D2CMPSpriteBuildPath, Iblis-Codex 1.14d 0x005FE610
// Source/D2CMP/SRC/SpriteCache.cpp).  D2R passes the context first and the output size alongside the
// buffer; all formatted paths go through the common formatter sub_000000014005FAE0.

struct D2GfxDataStrc_140C1FC20
{
    char pad00[0x08];
    int nFlags;                          // 0x08
    int nUnitType;                       // 0x0C
    int nUnitIndex;                      // 0x10
    int nMode;                           // 0x14
    int nOverlay;                        // 0x18
    unsigned int dwUnitToken;            // 0x1C
    unsigned int dwComponentToken;       // 0x20
    char pad24[0x0C];
    const char* szName;                  // 0x30
    char pad38[0x24];
    unsigned int dwFlags;                // 0x5C
};

extern int g_0000000141C2D40C;   // 0x0000000141C2D40C
int sub_000000014005FAE0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x000000014005FAE0
int sub_00000001414E6E40(const char* szLeft, const char* szRight);   // 0x00000001414E6E40

// 0x0000000140C1FC20
int D2CMPSpriteBuildPath(D2GfxDataStrc_140C1FC20* pContext, char* szOut, void* pOutSize, const char* szName)
{
    if (!*szName)
        goto Fail;

    const char* szFlatDir;
    switch (pContext->nUnitType)
    {
    case 3:
        if (!pContext->szName)
            goto Fail;
        szFlatDir = "data\global\missiles";
        szName = pContext->szName;
        goto FlatPath;

    case 4:
        if (!pContext->szName)
            goto Fail;
        if (pContext->nMode != 3 && pContext->nMode != 4)
            goto Fail;
        sub_000000014005FAE0(szOut, pOutSize, "%s\items\%s.dc6", "data\global", szName);
        return 1;

    case 6:
        if (!(pContext->nFlags & 2))
            goto Fail;
        if (pContext->nOverlay == 0x7A)
        {
            sub_000000014005FAE0(szOut, pOutSize, "%s\%s.dc6", "data\global\overlays", szName);
            return 1;
        }
        szFlatDir = "data\global\overlays";
        goto FlatPath;

    default:
    {
        int bDcc = g_0000000141C2D40C;
        if (bDcc && !sub_00000001414E6E40(szName, "OYTRlitTNhth"))
        {
            bDcc = 0;
            pContext->dwFlags &= ~1;
        }

        const char* szDir;
        switch (pContext->nUnitType)
        {
        case 0:
            szDir = "data\global\CHARS";
            break;

        case 1:
            szDir = "data\global\monsters";
            switch (pContext->nUnitIndex)
            {
            case 0xF3: case 0x11C: case 0x14D: case 0x220: case 0x22F: case 0x23A: case 0x2C1: case 0x2C5:
                if (!pContext->nMode)
                    bDcc = 0;
                break;

            case 0xF2: case 0xFB: case 0x16F: case 0x209: case 0x2C0:
                bDcc = 0;
                break;
            }
            break;

        case 2:
            if (pContext->nUnitIndex == 0x156 || pContext->nUnitIndex == 0x233)
                bDcc = 0;
            szDir = "data\global\objects";
            break;

        default:
            goto Fail;
        }

        char szToken[4];
        char szComponent[4];
        szToken[3] = 0;
        szComponent[3] = 0;
        const char* szUnitToken = (const char*)&pContext->dwUnitToken;
        const char* szComponentToken = (const char*)&pContext->dwComponentToken;
        szToken[0] = szUnitToken[0]; if (szUnitToken[0] == ' ') szToken[0] = 0;
        szToken[1] = szUnitToken[1]; if (szUnitToken[1] == ' ') szToken[1] = 0;
        szToken[2] = szUnitToken[2]; if (szUnitToken[2] == ' ') szToken[2] = 0;
        szComponent[0] = szComponentToken[0]; if (szComponentToken[0] == ' ') szComponent[0] = 0;
        szComponent[1] = szComponentToken[1]; if (szComponentToken[1] == ' ') szComponent[1] = 0;
        szComponent[2] = szComponentToken[2]; if (szComponentToken[2] == ' ') szComponent[2] = 0;

        if (bDcc)
        {
            sub_000000014005FAE0(szOut, pOutSize, "%s\%s\%s\%s.dcc", szDir, szToken, szComponent, szName);
            pContext->dwFlags |= 1;
        }
        else
        {
            sub_000000014005FAE0(szOut, pOutSize, "%s\%s\%s\%s.dc6", szDir, szToken, szComponent, szName);
        }
        return 1;
    }
    }

FlatPath:
    if (g_0000000141C2D40C)
    {
        sub_000000014005FAE0(szOut, pOutSize, "%s\%s.dcc", szFlatDir, szName);
        pContext->dwFlags |= 1;
    }
    else
    {
        sub_000000014005FAE0(szOut, pOutSize, "%s\%s.dc6", szFlatDir, szName);
    }
    return 1;

Fail:
    *szOut = 0;
    return 0;
}
