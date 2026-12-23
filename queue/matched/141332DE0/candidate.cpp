// Hands a pointer to a virtual member function (its vcall thunk at 0x140519EAC) to the dispatcher with the argument by address.
void sub_0000000140519EAC();   // 0x0000000140519EAC
struct Group_1413344F0;
typedef void (*Visit_1413344F0)(void* pObject, unsigned long long nValue);
void sub_00000001413344F0(Group_1413344F0* pThis, Visit_1413344F0 pfnVisit, void* pUnused, const unsigned long long* pValue);   // 0x00000001413344F0

// 0x0000000141332DE0
void sub_0000000141332DE0(void* p, void* arg, void* c)
{
    sub_00000001413344F0((Group_1413344F0*)p, reinterpret_cast<void(*)(void*,unsigned long long)>(sub_0000000140519EAC), c, (const unsigned long long*)&arg);
}
