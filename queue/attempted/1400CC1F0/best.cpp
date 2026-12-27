#include "D2Assert.h"
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

// How a file is asked for; the name comes back in it.
struct Request_1400F55C0
{
    int nKind;                              // 0x00
    char pad04[4];
    char b08;                               // 0x08
    unsigned char nComponent;               // 0x09
    char pad0A[0x40 - 0x0A];
    void* p40;                              // 0x40
    char pad48[0x60 - 0x48];
};
struct Info_1400CC1F0
{
    short nId;                              // 0x00
    char pad02;
    unsigned char nDirections;              // 0x03
};
struct CofHeader_1400CC1F0
{
    unsigned char nLayers;                  // 0x00
    unsigned char nFrames;                  // 0x01
    char pad02[0x1C - 0x02];
};
struct CofLayer_1400CC1F0 { char a[9]; };
struct File_1400CC1F0
{
    char pad00[0x18];
    CofHeader_1400CC1F0* pCofData;          // 0x18
};
struct State_1400CBFB0;
extern State_1400CBFB0 g_0000000141DE30E0;   // 0x0000000141DE30E0
void sub_00000001400CC030(unsigned char nType, void* pUnit, int nId, int nMode, int* pClass, char* szPath, unsigned long long nSize);   // 0x00000001400CC030
File_1400CC1F0* sub_00000001400C6250(State_1400CBFB0* pTable, const char* szPath);   // 0x00000001400C6250
File_1400CC1F0* sub_00000001400C6420(State_1400CBFB0* pTable, const char* szPath);   // 0x00000001400C6420
int sub_00000001400F4400(unsigned char nType, Request_1400F55C0* pRequest, int nMode, int nClass, File_1400CC1F0* pFile, Info_1400CC1F0* pInfo, void* pUnit, int nDirection);   // 0x00000001400F4400
int sub_0000000140C222E0(Request_1400F55C0* pRequest, void* p1, int n2);   // 0x0000000140C222E0
void sub_0000000140C22730(Request_1400F55C0* pRequest);   // 0x0000000140C22730

inline unsigned char* GetLayerOrder(CofHeader_1400CC1F0* pCofData, int nFrame, int nDirection)
{
    if (!pCofData)
        return nullptr;
    unsigned char* p = (unsigned char*)pCofData + sizeof(CofHeader_1400CC1F0);
    p = (unsigned char*)&((CofLayer_1400CC1F0*)p)[pCofData->nLayers];
    p += pCofData->nFrames;
    const int nOffset = nFrame * pCofData->nFrames * pCofData->nLayers + nDirection * pCofData->nLayers;
    return p + nOffset;
}

// Asks for the pictures of every part of a unit's body in one mode, for each of its directions.
// 0x00000001400CC1F0
void sub_00000001400CC1F0(unsigned char nType, void* pUnit, int nMode, Info_1400CC1F0* pInfo, int bNow)
{
    char szCofFileName[0x104];
    memset(szCofFileName, 0, sizeof(szCofFileName));
    int nClass;
    sub_00000001400CC030(nType, pUnit, pInfo->nId, nMode, &nClass, szCofFileName, sizeof(szCofFileName));
    File_1400CC1F0* ptCofData = sub_00000001400C6250(&g_0000000141DE30E0, szCofFileName);
    if (!ptCofData)
    {
        ptCofData = sub_00000001400C6420(&g_0000000141DE30E0, szCofFileName);
        D2_ASSERT(ptCofData);
    }

    CofHeader_1400CC1F0* lpbCofData = ptCofData->pCofData;
    D2_ASSERT(lpbCofData);
    unsigned char* lpbCompByte = GetLayerOrder(lpbCofData, 0, 0);
    D2_ASSERT(lpbCompByte);
    for (int i = 0; i < lpbCofData->nLayers; ++i)
    {
        const unsigned char eComponent = lpbCompByte[i];
        D2_ASSERT(eComponent < 16);
        if (pInfo->nDirections)
        {
            for (unsigned int nDirection = 0; nDirection < pInfo->nDirections; ++nDirection)
            {
                Request_1400F55C0 tRequest = {};
                tRequest.nComponent = eComponent;
                if (!sub_00000001400F4400(nType, &tRequest, nMode, nClass, ptCofData, pInfo, pUnit, nDirection))
                    continue;
                if (bNow)
                {
                    if (!sub_0000000140C222E0(&tRequest, (void*)1, 1))
                    {
                        tRequest.p40 = nullptr;
                        sub_0000000140C22730(&tRequest);
                    }
                }
                else
                    sub_0000000140C222E0(&tRequest, nullptr, 0);
            }
        }
        else
        {
            Request_1400F55C0 tRequest = {};
            tRequest.nComponent = eComponent;
            if (!sub_00000001400F4400(nType, &tRequest, nMode, nClass, ptCofData, pInfo, pUnit, 0))
                continue;
            if (bNow)
            {
                if (!sub_0000000140C222E0(&tRequest, (void*)1, 1))
                {
                    tRequest.p40 = nullptr;
                    sub_0000000140C22730(&tRequest);
                }
            }
            else
                sub_0000000140C222E0(&tRequest, nullptr, 0);
        }
    }
}
