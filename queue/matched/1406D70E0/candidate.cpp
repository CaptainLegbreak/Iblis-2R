#include "D2R/Allocator.h"
struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
inline void FreeBuffer_1406D70E0(void* p) {IAllocator* allocator=GetAllocator();if(p)allocator->Free(p);}
struct String_1406D70E0 {void* pData;unsigned long long nLength;long long nCapacity;
 ~String_1406D70E0() {if(nCapacity>=0){void* old=pData;sub_0000000140B3AC60()->Free(old);}}
 static void operator delete(void* p) noexcept {FreeBuffer_1406D70E0(p);}
};
struct Array_1406D70E0 {String_1406D70E0** ppData;int nCapacity,nCount;~Array_1406D70E0();};
// Destroys all strings and releases their pointer buffer.
// 0x00000001406D70E0
Array_1406D70E0::~Array_1406D70E0() {for(int i=0;i<nCount;++i)delete ppData[i];FreeBuffer_1406D70E0(ppData);}
