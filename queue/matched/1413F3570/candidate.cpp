struct Result_1413F3570
{
	void* pValue;

	Result_1413F3570() : pValue(nullptr) {}
};

Result_1413F3570 sub_00000001413EB470(void* pArgument, void* pValue);   // 0x00000001413EB470

struct Provider_1413F3570
{
	virtual void Slot00();
	virtual void* GetValue();

	Result_1413F3570 Make(void* pArgument);
};

// 0x00000001413F3570
Result_1413F3570 Provider_1413F3570::Make(void* pArgument)
{
	return sub_00000001413EB470(pArgument, GetValue());
}
