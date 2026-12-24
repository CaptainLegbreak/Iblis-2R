#include "D2Assert.h"
struct D2UnitStrc { int dwUnitType; unsigned int dwClassId; };
struct ClassMap_1402385C0 { unsigned int nClass; int nValue; };
extern ClassMap_1402385C0 g_0000000141C3A270[8]; // 0x0000000141C3A270
// Maps the player form or class through a table; monsters use the common type.
// 0x00000001402385C0
int sub_00000001402385C0(D2UnitStrc* pUnit,unsigned char nForm,int bFlag) {
    D2_ASSERT(pUnit);
    int nResult=-1;
    switch(pUnit->dwUnitType) {
        case 0:
            switch(nForm) {
                case 1: nResult=6; break;
                case 2: nResult=7; break;
                case 3: nResult=9; break;
                case 4: switch(bFlag) { case 0: nResult=8; break; default: nResult=10; break; } break;
                default:
                    for(unsigned int i=0;i<8;++i) {
                        if(pUnit->dwClassId==g_0000000141C3A270[i].nClass) {
                            nResult=g_0000000141C3A270[i].nValue;
                            break;
                        }
                    }
            }
            break;
        case 1: nResult=5; break;
    }
    return nResult;
}


