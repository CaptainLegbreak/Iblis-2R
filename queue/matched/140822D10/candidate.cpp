extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);

void sub_0000000140BC7350(const char* szName);   // 0x0000000140BC7350
void sub_0000000140821E10(void* p);   // 0x0000000140821E10

struct Network_140822D10
{
	char pad00[0x18];
	void* hWakeEvent;   // +0x18
};

// 0x0000000140822D10
int sub_0000000140822D10(Network_140822D10* pNetwork)
{
	sub_0000000140BC7350("bs Network");
	sub_0000000140821E10(pNetwork);
	SetEvent(pNetwork->hWakeEvent);
	return 0;
}
