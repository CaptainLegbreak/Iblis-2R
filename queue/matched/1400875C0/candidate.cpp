// iblis: std:c++17
// A function object's call: moves its argument (a 4-byte movable handle, zeroed when moved from) into a by-value
// temporary and calls the stored function pointer, returning its result through the hidden result pointer.
// std::exchange (no system headers here)
inline int Exchange(int& nValue, int nNew)
{
	int nOld = nValue;
	nValue = nNew;
	return nOld;
}

struct Handle_00000001400875C0
{
	int nValue;
	Handle_00000001400875C0(Handle_00000001400875C0&& tOther) : nValue(Exchange(tOther.nValue, 0)) {}
};

struct Result_00000001400875C0
{
	void* pValue;
	Result_00000001400875C0(const Result_00000001400875C0& tOther);
};

typedef Result_00000001400875C0 (*Callback_00000001400875C0)(Handle_00000001400875C0 tHandle);

struct Function_00000001400875C0
{
	void* pVtbl;                                  // +0x00
	Callback_00000001400875C0 pfnCallback;        // +0x08

	Result_00000001400875C0 Call(Handle_00000001400875C0&& tHandle);
};

// 0x00000001400875C0
Result_00000001400875C0 Function_00000001400875C0::Call(Handle_00000001400875C0&& tHandle)
{
	return pfnCallback(static_cast<Handle_00000001400875C0&&>(tHandle));
}
