typedef decltype(nullptr) nullptr_t;
template <class T> struct RemoveRef { typedef T Type; };
template <class T> struct RemoveRef<T&> { typedef T Type; };
template <class T> inline typename RemoveRef<T>::Type&& Move(T&& t) { return static_cast<typename RemoveRef<T>::Type&&>(t); }

struct Handle_1406CE840
{
	int nId;
	Handle_1406CE840(Handle_1406CE840&& tOther) : nId(tOther.nId) { tOther.nId = 0; }
	~Handle_1406CE840();
};

struct Result_1406CE840
{
	void* p;
	~Result_1406CE840();
};

struct Inner_1406CE840
{
	Result_1406CE840 Add(Handle_1406CE840 tHandle);   // 0x00000001406CDF60
};

struct Outer_1406CE840
{
	char pad00[8];
	Inner_1406CE840 tInner;   // +0x08
	Result_1406CE840 Add(Handle_1406CE840&& tHandle);
};

// 0x00000001406CE840
Result_1406CE840 Outer_1406CE840::Add(Handle_1406CE840&& tHandle)
{
	return tInner.Add(Move(tHandle));
}
