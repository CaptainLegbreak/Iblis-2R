
#include "D2Assert.h"
struct Descriptor_140200D50{char unknown0[0x24];int nCount,nMode;};
struct State_140200D50{char unknown0[0x18];Descriptor_140200D50* pDescriptor;};
struct Unit_140200D50{char unknown0[0x5C];unsigned int n5C,n60;char unknown64[0x100-0x64];State_140200D50* pState;};
struct Event_140200D50{Unit_140200D50* pUnit;int nState,nType,nExtra;bool bFlag;Event_140200D50(Unit_140200D50* unit,int state):nExtra(-1){pUnit=unit;nState=state;nType=1;bFlag=true;}};
char* sub_000000014028B4C0(); // 0x000000014028B4C0
void sub_00000001400780C0(char*,const Event_140200D50*); // 0x00000001400780C0
// iblis: differs the shared signal insertion uses this proven24-byte packet, rather than a bool payload.
// 0x0000000140200D50
int sub_0000000140200D50(Unit_140200D50* unit,int state){D2_ASSERT(unit);if(!unit->pState)return 0;auto descriptor=unit->pState->pDescriptor;if(!descriptor)return 0;--descriptor->nCount;if(descriptor->nMode!=1){if(descriptor->nCount>0){unit->n5C=0;unit->n60=0;}Event_140200D50 event(unit,state);sub_00000001400780C0(sub_000000014028B4C0()+0x288,&event);}return 1;}
