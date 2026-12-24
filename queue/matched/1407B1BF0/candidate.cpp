extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);

void sub_0000000140B4CEE0(const char* szName);   // 0x0000000140B4CEE0
void sub_00000001407B0CF0(void* p);   // 0x00000001407B0CF0

struct Network_1407B1BF0
{
	char pad00[0x18];
	void* hWakeEvent;   // +0x18
};

// 0x00000001407B1BF0
int sub_00000001407B1BF0(Network_1407B1BF0* pNetwork)
{
	sub_0000000140B4CEE0("bs Network");
	sub_00000001407B0CF0(pNetwork);
	SetEvent(pNetwork->hWakeEvent);
	return 0;
}
