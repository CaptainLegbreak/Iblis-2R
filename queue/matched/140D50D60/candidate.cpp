struct Base_0000000140D50D60
{
	char aPad[0x38];
};

struct Interface_0000000140D50D60
{
	int nDummy;
};

struct Object_0000000140D50D60 : Base_0000000140D50D60, Interface_0000000140D50D60
{
	char aPad3C[0x1C0 - 0x3C];
	int n1C0;                       // +0x1C0
	void* p1C8;                     // +0x1C8
};

void sub_0000000140D2F670(Object_0000000140D50D60* pObject, void* pData, int nSize);   // 0x0000000140D2F670

// 0x0000000140D50D60
int sub_0000000140D50D60(Interface_0000000140D50D60* pInterface)
{
	Object_0000000140D50D60* pObject = static_cast<Object_0000000140D50D60*>(pInterface);
	sub_0000000140D2F670(pObject, pObject->p1C8, pObject->n1C0);
	return 0;
}
