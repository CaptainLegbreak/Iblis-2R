// 0x0000000140486260  CLIENTS_SetExperienceLoss (D2MOO, Clients.cpp): stores the experience lost on death
// mxl2012-d2r ties it to the death penalty path (1.13c 0x6fc583a0).

#include "D2Assert.h"

struct D2ClientStrc
{
    char _unk0x00[0x68C];
    int nExpLoss;                                    // +0x68C
};

// 0x0000000140486260
void CLIENTS_SetExperienceLoss(D2ClientStrc* pClient, int nExpLoss)
{
#line 2675 "D2Game\\src\\Game\\Clients.cpp"
    D2_ASSERT(nExpLoss >= 0);

    pClient->nExpLoss = nExpLoss;
}
