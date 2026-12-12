typedef decltype(nullptr) nullptr_t;
template <class T> struct RemoveRef { typedef T Type; };
template <class T> struct RemoveRef<T&> { typedef T Type; };
template <class T> inline typename RemoveRef<T>::Type&& Move(T&& t) { return static_cast<typename RemoveRef<T>::Type&&>(t); }

struct Handle_140087870
{
	int nId;
	Handle_140087870(Handle_140087870&& tOther) : nId(tOther.nId) { tOther.nId = 0; }
	~Handle_140087870();
};

struct Result_140087870
{
	void* p;
	~Result_140087870();
};

struct Inner_140087870
{
	Result_140087870 Add(Handle_140087870 tHandle);   // 0x00000001400823D0
};

struct Outer_140087870 : Inner_140087870
{

	Result_140087870 Add(Handle_140087870&& tHandle);
};

// 0x0000000140087870
Result_140087870 Outer_140087870::Add(Handle_140087870&& tHandle)
{
	auto fn = [&]() { return Inner_140087870::Add(Move(tHandle)); };
	return fn();
}
