#include <cstring>
#include <new>
#include <cstdint>
struct IAllocator{virtual void S0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct DefaultAllocator;
extern DefaultAllocator g_DefaultAllocator; // 0x141F2E6B8
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern IAllocator* g_pAllocator; // 0x141F2E780
extern void* g_000000014171D658[]; // 0x14171D658
struct Value{char data[268];};
extern const Value g_0000000141645A00; // 0x141645A00
struct Control{const void* table;int strong,weak;Value value;Control(){strong=1;weak=1;table=g_000000014171D658;memcpy(&value,&g_0000000141645A00,sizeof(Value));}};
struct Shared{Value* value;Control* control;};
// non-original: initialized control/value prefix and external vtable identities; complete shared allocation class unknown. Payload address uses integer addition to model observed null+10h result without null-member arithmetic.
// 0x1403080A0
Shared* sub_00000001403080A0(void*,Shared* result){auto allocator=g_pAllocator;if(!allocator){*reinterpret_cast<const void**>(&g_DefaultAllocator)=(char*)g_0000000141788AB8;allocator=reinterpret_cast<IAllocator*>(&g_DefaultAllocator);g_pAllocator=allocator;}auto memory=allocator->Allocate(0x120,16);Control* control;if(memory)control=new(memory)Control;else control=nullptr;result->control=control;result->value=reinterpret_cast<Value*>(reinterpret_cast<uintptr_t>(control)+16);return result;}
