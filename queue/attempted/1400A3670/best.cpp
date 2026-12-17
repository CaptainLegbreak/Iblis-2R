// iblis: std:c++17

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
struct Entry_1400A3670{char unknown0[0x40];int nState;int n44;};
struct Array_1400A3670{Entry_1400A3670* pData;unsigned long long nCapacity;};
void sub_00000001400A3710(Array_1400A3670*,int); // 0x00000001400A3710
struct Object_1400A3670{void* pVtbl;Array_1400A3670 entries;char unk18[0x70-0x18];unsigned long long nIndex;void* pLock;bool bReady;};
inline Entry_1400A3670* GetEntry_1400A3670(Object_1400A3670* p){if(!p->entries.nCapacity)sub_00000001400A3710(&p->entries,1);return &p->entries.pData[p->nIndex];}
// 0x00000001400A3670
Entry_1400A3670* sub_00000001400A3670(Object_1400A3670* p){AcquireSRWLockExclusive(&p->pLock);Entry_1400A3670* pResult;if(p->entries.nCapacity==0)sub_00000001400A3710(&p->entries,1);if(p->bReady)pResult=&p->entries.pData[p->nIndex];else{pResult=GetEntry_1400A3670(p);pResult->nState=1;p->bReady=true;}ReleaseSRWLockExclusive(&p->pLock);return pResult;}
