typedef decltype(nullptr) nullptr_t;
template <class T> struct RemoveRef { typedef T Type; };
template <class T> struct RemoveRef<T&> { typedef T Type; };
template <class T> inline typename RemoveRef<T>::Type&& Move(T&& t) { return static_cast<typename RemoveRef<T>::Type&&>(t); }

struct Handle_1404C5D50
{
	int nId;
	Handle_1404C5D50(Handle_1404C5D50&& tOther) : nId(tOther.nId) { tOther.nId = 0; }
	~Handle_1404C5D50();
};

struct Result_1404C5D50
{
	void* p;
	~Result_1404C5D50();
};

struct Inner_1404C5D50
{
	Result_1404C5D50 Add(Handle_1404C5D50 tHandle);   // 0x00000001404C5AC0
};

struct Outer_1404C5D50
{
	char pad00[8];
	Inner_1404C5D50 tInner;   // +0x08
	Result_1404C5D50 Add(Handle_1404C5D50&& tHandle);
};

// 0x00000001404C5D50
Result_1404C5D50 Outer_1404C5D50::Add(Handle_1404C5D50&& tHandle)
{
	return tInner.Add(Move(tHandle));
}
