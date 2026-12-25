// bgs::protocol::Header::MergeFrom(const Header&), as protoc wrote it in rpc_types.pb.cc
// (Source/Proto/README.md). The class is a stand-in with the generated fields and accessors, because the real name
// belongs to the MergeFrom(const Message&) overload.
#include "bgs/low/pb/client/rpc_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

struct Message_1411EAE30
{
  const void* vtable_;
  ::google::protobuf::UnknownFieldSet _unknown_fields_;
  ::google::protobuf::uint32 _has_bits_[1];
  mutable int _cached_size_;
  ::google::protobuf::uint32 service_id_;
  ::google::protobuf::uint32 method_id_;
  ::google::protobuf::uint64 object_id_;
  ::google::protobuf::uint32 token_;
  ::google::protobuf::uint32 size_;
  ::google::protobuf::RepeatedPtrField< ::bgs::protocol::ErrorInfo > error_;
  ::google::protobuf::uint32 status_;
  bool is_response_;
  ::google::protobuf::uint64 timeout_;
  ::google::protobuf::RepeatedPtrField< ::bgs::protocol::ProcessId > forward_targets_;
  ::google::protobuf::string* client_id_;
  ::google::protobuf::RepeatedPtrField< ::bgs::protocol::FanoutTarget > fanout_target_;
  ::google::protobuf::RepeatedPtrField< ::google::protobuf::string> client_id_fanout_target_;
  ::google::protobuf::uint32 service_hash_;
  ::google::protobuf::uint32 sender_token_;
  ::google::protobuf::string* client_record_;
  ::google::protobuf::string* original_sender_;
  ::google::protobuf::string* error_reason_;
  ::google::protobuf::uint32 router_label_;

  bool has_service_id() const {
    return (_has_bits_[0] & 0x00000001u) != 0;
  }
  void set_has_service_id() {
    _has_bits_[0] |= 0x00000001u;
  }
  ::google::protobuf::uint32 service_id() const {
    return service_id_;
  }
  void set_service_id(::google::protobuf::uint32 value) {
    set_has_service_id();
    service_id_ = value;
  }
  bool has_method_id() const {
    return (_has_bits_[0] & 0x00000002u) != 0;
  }
  void set_has_method_id() {
    _has_bits_[0] |= 0x00000002u;
  }
  ::google::protobuf::uint32 method_id() const {
    return method_id_;
  }
  void set_method_id(::google::protobuf::uint32 value) {
    set_has_method_id();
    method_id_ = value;
  }
  bool has_token() const {
    return (_has_bits_[0] & 0x00000004u) != 0;
  }
  void set_has_token() {
    _has_bits_[0] |= 0x00000004u;
  }
  ::google::protobuf::uint32 token() const {
    return token_;
  }
  void set_token(::google::protobuf::uint32 value) {
    set_has_token();
    token_ = value;
  }
  bool has_object_id() const {
    return (_has_bits_[0] & 0x00000008u) != 0;
  }
  void set_has_object_id() {
    _has_bits_[0] |= 0x00000008u;
  }
  ::google::protobuf::uint64 object_id() const {
    return object_id_;
  }
  void set_object_id(::google::protobuf::uint64 value) {
    set_has_object_id();
    object_id_ = value;
  }
  bool has_size() const {
    return (_has_bits_[0] & 0x00000010u) != 0;
  }
  void set_has_size() {
    _has_bits_[0] |= 0x00000010u;
  }
  ::google::protobuf::uint32 size() const {
    return size_;
  }
  void set_size(::google::protobuf::uint32 value) {
    set_has_size();
    size_ = value;
  }
  bool has_status() const {
    return (_has_bits_[0] & 0x00000020u) != 0;
  }
  void set_has_status() {
    _has_bits_[0] |= 0x00000020u;
  }
  ::google::protobuf::uint32 status() const {
    return status_;
  }
  void set_status(::google::protobuf::uint32 value) {
    set_has_status();
    status_ = value;
  }
  bool has_timeout() const {
    return (_has_bits_[0] & 0x00000080u) != 0;
  }
  void set_has_timeout() {
    _has_bits_[0] |= 0x00000080u;
  }
  ::google::protobuf::uint64 timeout() const {
    return timeout_;
  }
  void set_timeout(::google::protobuf::uint64 value) {
    set_has_timeout();
    timeout_ = value;
  }
  bool has_is_response() const {
    return (_has_bits_[0] & 0x00000100u) != 0;
  }
  void set_has_is_response() {
    _has_bits_[0] |= 0x00000100u;
  }
  bool is_response() const {
    return is_response_;
  }
  void set_is_response(bool value) {
    set_has_is_response();
    is_response_ = value;
  }
  bool has_service_hash() const {
    return (_has_bits_[0] & 0x00000400u) != 0;
  }
  void set_has_service_hash() {
    _has_bits_[0] |= 0x00000400u;
  }
  ::google::protobuf::uint32 service_hash() const {
    return service_hash_;
  }
  void set_service_hash(::google::protobuf::uint32 value) {
    set_has_service_hash();
    service_hash_ = value;
  }
  bool has_client_id() const {
    return (_has_bits_[0] & 0x00000800u) != 0;
  }
  void set_has_client_id() {
    _has_bits_[0] |= 0x00000800u;
  }
  const ::google::protobuf::string& client_id() const {
    return *client_id_;
  }
  bool has_client_record() const {
    return (_has_bits_[0] & 0x00004000u) != 0;
  }
  void set_has_client_record() {
    _has_bits_[0] |= 0x00004000u;
  }
  const ::google::protobuf::string& client_record() const {
    return *client_record_;
  }
  bool has_original_sender() const {
    return (_has_bits_[0] & 0x00008000u) != 0;
  }
  void set_has_original_sender() {
    _has_bits_[0] |= 0x00008000u;
  }
  const ::google::protobuf::string& original_sender() const {
    return *original_sender_;
  }
  bool has_sender_token() const {
    return (_has_bits_[0] & 0x00010000u) != 0;
  }
  void set_has_sender_token() {
    _has_bits_[0] |= 0x00010000u;
  }
  ::google::protobuf::uint32 sender_token() const {
    return sender_token_;
  }
  void set_sender_token(::google::protobuf::uint32 value) {
    set_has_sender_token();
    sender_token_ = value;
  }
  bool has_router_label() const {
    return (_has_bits_[0] & 0x00020000u) != 0;
  }
  void set_has_router_label() {
    _has_bits_[0] |= 0x00020000u;
  }
  ::google::protobuf::uint32 router_label() const {
    return router_label_;
  }
  void set_router_label(::google::protobuf::uint32 value) {
    set_has_router_label();
    router_label_ = value;
  }
  bool has_error_reason() const {
    return (_has_bits_[0] & 0x00040000u) != 0;
  }
  void set_has_error_reason() {
    _has_bits_[0] |= 0x00040000u;
  }
  const ::google::protobuf::string& error_reason() const {
    return *error_reason_;
  }

  const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
  ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
  void MergeFrom(const Message_1411EAE30& from);
};

// The array inside every RepeatedPtrField (google/protobuf/repeated_field.h). MergeFrom is the header's own, with the element type's
// Add() and MergeFrom() passed in, because retail keeps those out of line.
struct Array_1409EF5D0
{
  void** ppElements;       // 0x00
  int nSize;      // 0x08
  int nAllocated;    // 0x0C
  int nCapacity;        // 0x10
  void Reserve(int nMinimum);   // 0x00000001409EF5D0
  template <class TypeHandler>
  __forceinline void MergeFrom(const Array_1409EF5D0& other);
};

struct RepeatedPtrField_1406D71E0
{
  void MergeFrom(const RepeatedPtrField_1406D71E0& other);   // 0x00000001406D71E0
};

struct Message_1411EB960;
struct RepeatedPtrField_1411EB960;
Message_1411EB960* sub_00000001411EB960(RepeatedPtrField_1411EB960* pField);   // 0x00000001411EB960
struct Message_00000001411E7E10
{
  void MergeFrom(const Message_00000001411E7E10& from);   // 0x00000001411E7E10
};

struct Message_14110D310;
struct RepeatedPtrField_14110D310;
Message_14110D310* sub_00000001411EBA10(RepeatedPtrField_14110D310* pField);   // 0x00000001411EBA10
struct Message_00000001411E6900
{
  void MergeFrom(const Message_00000001411E6900& from);   // 0x00000001411E6900
};

struct Message_140131720;
Message_140131720* sub_00000001411EBAC0(Array_1409EF5D0* pField);   // 0x00000001411EBAC0
struct Message_00000001411E88E0
{
  void MergeFrom(const Message_00000001411E88E0& from);   // 0x00000001411E88E0
};

struct ErrorInfoHandler
{
  typedef Message_00000001411E7E10 Type;
  static void* Add(Array_1409EF5D0* pField) { return sub_00000001411EB960(reinterpret_cast<RepeatedPtrField_1411EB960*>(pField)); }
};
struct ProcessIdHandler
{
  typedef Message_00000001411E6900 Type;
  static void* Add(Array_1409EF5D0* pField) { return sub_00000001411EBA10(reinterpret_cast<RepeatedPtrField_14110D310*>(pField)); }
};
struct FanoutTargetHandler
{
  typedef Message_00000001411E88E0 Type;
  static void* Add(Array_1409EF5D0* pField) { return sub_00000001411EBAC0(pField); }
};

template <class TypeHandler>
__forceinline void Array_1409EF5D0::MergeFrom(const Array_1409EF5D0& other) {
#line 923 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\protobuf_blz\\2.6.0.31\\include\\google\\protobuf\\repeated_field.h"
  GOOGLE_CHECK_NE(&other, this);
  Reserve(nSize + other.nSize);
  for (int i = 0; i < other.nSize; i++) {
    typedef typename TypeHandler::Type Type;
    Type* to = static_cast<Type*>(TypeHandler::Add(this));
    GOOGLE_DCHECK_GE(i, 0);
    GOOGLE_DCHECK_LT(i, other.nSize);
    to->MergeFrom(*static_cast<const Type*>(other.ppElements[i]));
  }
}

// Header::set_client_id(const string&), which retail keeps out of line
struct Message_1410E0850;
struct ProtoString_14132B2C0;
void sub_00000001410E0850(Message_1410E0850* pThis, const ProtoString_14132B2C0* pValue);   // 0x00000001410E0850

// A string field's set_ as link-time code generation inlined it: the string's operator new and constructor, and
// string::assign(const string&)
static __forceinline void SetString(::google::protobuf::string*& pField, const ::google::protobuf::string& tValue)
{
  if (pField == &::google::protobuf::internal::GetEmptyStringAlreadyInited())
    pField = new ::google::protobuf::string;
  ::google::protobuf::string* pString = pField;
  if (pString != &tValue)
    pString->assign(tValue.data(), tValue.size());
}

// 0x00000001411EAE30
#line 3055 "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bgs-sdk\\6.3.1\\src\\low\\pb\\client\\rpc_types.pb.cc"
void Message_1411EAE30::MergeFrom(const Message_1411EAE30& from) {
  GOOGLE_CHECK_NE(&from, this);
  Array_1409EF5D0* pField = reinterpret_cast<Array_1409EF5D0*>(&error_);
  pField->MergeFrom<ErrorInfoHandler>(reinterpret_cast<const Array_1409EF5D0&>(from.error_));
  pField = reinterpret_cast<Array_1409EF5D0*>(&forward_targets_);
  pField->MergeFrom<ProcessIdHandler>(reinterpret_cast<const Array_1409EF5D0&>(from.forward_targets_));
  Array_1409EF5D0* pFanout = reinterpret_cast<Array_1409EF5D0*>(&fanout_target_);
  pFanout->MergeFrom<FanoutTargetHandler>(reinterpret_cast<const Array_1409EF5D0&>(from.fanout_target_));
  reinterpret_cast<RepeatedPtrField_1406D71E0*>(&client_id_fanout_target_)->MergeFrom(
      reinterpret_cast<const RepeatedPtrField_1406D71E0&>(from.client_id_fanout_target_));
  if (from._has_bits_[0 / 32] & (0xffu << (0 % 32))) {
    if (from.has_service_id()) {
      set_service_id(from.service_id());
    }
    if (from.has_method_id()) {
      set_method_id(from.method_id());
    }
    if (from.has_token()) {
      set_token(from.token());
    }
    if (from.has_object_id()) {
      set_object_id(from.object_id());
    }
    if (from.has_size()) {
      set_size(from.size());
    }
    if (from.has_status()) {
      set_status(from.status());
    }
    if (from.has_timeout()) {
      set_timeout(from.timeout());
    }
  }
  if (from._has_bits_[8 / 32] & (0xffu << (8 % 32))) {
    if (from.has_is_response()) {
      set_is_response(from.is_response());
    }
    if (from.has_service_hash()) {
      set_service_hash(from.service_hash());
    }
    if (from.has_client_id()) {
      sub_00000001410E0850(reinterpret_cast<Message_1410E0850*>(this),
                           reinterpret_cast<const ProtoString_14132B2C0*>(&from.client_id()));
    }
    if (from.has_client_record()) {
      const ::google::protobuf::string& tValue = from.client_record();
      set_has_client_record();
      SetString(client_record_, tValue);
    }
    if (from.has_original_sender()) {
      const ::google::protobuf::string& tValue = from.original_sender();
      set_has_original_sender();
      SetString(original_sender_, tValue);
    }
  }
  if (from._has_bits_[16 / 32] & (0xffu << (16 % 32))) {
    if (from.has_sender_token()) {
      set_sender_token(from.sender_token());
    }
    if (from.has_router_label()) {
      set_router_label(from.router_label());
    }
    if (from.has_error_reason()) {
      const ::google::protobuf::string& tValue = from.error_reason();
      set_has_error_reason();
      SetString(error_reason_, tValue);
    }
  }
  mutable_unknown_fields()->MergeFrom(from.unknown_fields());
}
