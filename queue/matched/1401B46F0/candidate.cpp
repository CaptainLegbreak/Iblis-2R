
#include "D2Assert.h"
struct Descriptor_1401B46F0{char unknown0[0x24];int nCount,nMode;};
struct State_1401B46F0{char unknown0[0x18];Descriptor_1401B46F0* pDescriptor;};
struct Unit_1401B46F0{char unknown0[0x5C];unsigned int n5C,n60;char unknown64[0x100-0x64];State_1401B46F0* pState;};
struct Event_1401B46F0{Unit_1401B46F0* pUnit;int nState,nType,nExtra;bool bFlag;Event_1401B46F0(Unit_1401B46F0* unit,int state):nExtra(-1){pUnit=unit;nState=state;nType=1;bFlag=true;}};
struct Registry_140244490;
Registry_140244490* Events();   // 0x0000000140244490
void Notify(char*,const Event_1401B46F0*); // 0x000000014006E4A0
// iblis: differs the shared signal insertion uses this proven24-byte packet, rather than a bool payload.
// 0x00000001401B46F0
int sub_00000001401B46F0(Unit_1401B46F0* unit,int state){D2_ASSERT(unit);if(!unit->pState)return 0;auto descriptor=unit->pState->pDescriptor;if(!descriptor)return 0;--descriptor->nCount;if(descriptor->nMode!=1){if(descriptor->nCount>0){unit->n5C=0;unit->n60=0;}Event_1401B46F0 event(unit,state);Notify(((char*)Events())+0x288,&event);}return 1;}
