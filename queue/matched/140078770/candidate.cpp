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

struct Handle_0000000140078770
{
	int nValue;
	Handle_0000000140078770(Handle_0000000140078770&& tOther) : nValue(Exchange(tOther.nValue, 0)) {}
};

struct Result_0000000140078770
{
	void* pValue;
	Result_0000000140078770(const Result_0000000140078770& tOther);
};

typedef Result_0000000140078770 (*Callback_0000000140078770)(Handle_0000000140078770 tHandle);

struct Function_0000000140078770
{
	void* pVtbl;                                  // +0x00
	Callback_0000000140078770 pfnCallback;        // +0x08

	Result_0000000140078770 Call(Handle_0000000140078770&& tHandle);
};

// 0x0000000140078770
Result_0000000140078770 Function_0000000140078770::Call(Handle_0000000140078770&& tHandle)
{
	return pfnCallback(static_cast<Handle_0000000140078770&&>(tHandle));
}
