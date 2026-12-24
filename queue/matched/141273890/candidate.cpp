// bgs::protocol::connection::v1::ClientSdkVersionInfo::New, as protoc wrote it in connection_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "bgs/low/pb/client/connection_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace connection {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ClientSdkVersionInfo* ClientSdkVersionInfo_default_instance_;   // 0x0000000141E102B8
}  // namespace v1
}  // namespace connection
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::connection::v1::ClientSdkVersionInfo::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  sdk_name_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  sdk_version_ = NULL;
  protocol_version_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::connection::v1::ClientSdkVersionInfo::ClientSdkVersionInfo()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.connection.v1.ClientSdkVersionInfo)
}

IBLIS_SHDTOR void bgs::protocol::connection::v1::ClientSdkVersionInfo::SharedDtor() {
  if (sdk_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete sdk_name_;
  }
  if (this != ClientSdkVersionInfo_default_instance_) {
    delete sdk_version_;
    delete protocol_version_;
  }
}

IBLIS_DTOR bgs::protocol::connection::v1::ClientSdkVersionInfo::~ClientSdkVersionInfo() {
  // @@protoc_insertion_point(destructor:bgs.protocol.connection.v1.ClientSdkVersionInfo)
  SharedDtor();
}

// 0x0000000141273890
bgs::protocol::connection::v1::ClientSdkVersionInfo* bgs::protocol::connection::v1::ClientSdkVersionInfo::New() const {
  return new ClientSdkVersionInfo;
}
