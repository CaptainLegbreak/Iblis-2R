struct Result_141481BC0
{
	void* pValue;

	Result_141481BC0() : pValue(nullptr) {}
};

Result_141481BC0 sub_0000000141479AB0(void* pArgument, void* pValue);   // 0x0000000141479AB0

struct Provider_141481BC0
{
	virtual void Slot00();
	virtual void* GetValue();

	Result_141481BC0 Make(void* pArgument);
};

// 0x0000000141481BC0
Result_141481BC0 Provider_141481BC0::Make(void* pArgument)
{
	return sub_0000000141479AB0(pArgument, GetValue());
}
