// Hands a pointer to a virtual member function (its vcall thunk at 0x1409E9B94) to the dispatcher with the argument by address.
void sub_00000001409E9B94();   // 0x00000001409E9B94
struct Group_1412ADA20;
typedef void (*Visit_1412ADA20)(void* pObject, unsigned long long nValue);
void sub_00000001412ADA20(Group_1412ADA20* pThis, Visit_1412ADA20 pfnVisit, void* pUnused, const unsigned long long* pValue);   // 0x00000001412ADA20

// 0x00000001412DF2E0
void sub_00000001412DF2E0(void* p, void* arg, void* c)
{
    sub_00000001412ADA20((Group_1412ADA20*)p, reinterpret_cast<void(*)(void*,unsigned long long)>(sub_00000001409E9B94), c, (const unsigned long long*)&arg);
}
