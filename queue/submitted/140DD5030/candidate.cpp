struct Base_0000000140DD5030
{
	char aPad[0x38];
};

struct Interface_0000000140DD5030
{
	int nDummy;
};

struct Object_0000000140DD5030 : Base_0000000140DD5030, Interface_0000000140DD5030
{
	char aPad3C[0x1C0 - 0x3C];
	int n1C0;                       // +0x1C0
	void* p1C8;                     // +0x1C8
};

void sub_0000000140DB3940(Object_0000000140DD5030* pObject, void* pData, int nSize);   // 0x0000000140DB3940

// 0x0000000140DD5030
int sub_0000000140DD5030(Interface_0000000140DD5030* pInterface)
{
	Object_0000000140DD5030* pObject = static_cast<Object_0000000140DD5030*>(pInterface);
	sub_0000000140DB3940(pObject, pObject->p1C8, pObject->n1C0);
	return 0;
}
