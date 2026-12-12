typedef decltype(nullptr) nullptr_t;
template <class T> struct RemoveRef { typedef T Type; };
template <class T> struct RemoveRef<T&> { typedef T Type; };
template <class T> inline typename RemoveRef<T>::Type&& Move(T&& t) { return static_cast<typename RemoveRef<T>::Type&&>(t); }

struct Handle_1400876C0
{
	int nId;
	Handle_1400876C0(Handle_1400876C0&& tOther) : nId(tOther.nId) { tOther.nId = 0; }
	~Handle_1400876C0();
};

struct Result_1400876C0
{
	void* p;
	~Result_1400876C0();
};

struct Inner_1400876C0
{
	Result_1400876C0 Add(Handle_1400876C0 tHandle);   // 0x0000000140082110
};

struct Outer_1400876C0 : Inner_1400876C0
{

	Result_1400876C0 Add(Handle_1400876C0&& tHandle);
};

// 0x00000001400876C0
Result_1400876C0 Outer_1400876C0::Add(Handle_1400876C0&& tHandle)
{
	auto fn = [&]() { return Inner_1400876C0::Add(Move(tHandle)); };
	return fn();
}
