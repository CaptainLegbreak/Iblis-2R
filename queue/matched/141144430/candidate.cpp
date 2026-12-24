// bgs::protocol::authentication::v1::VersionInfoNotification::mutable_version_info, as protoc wrote it in authentication_service.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_VersionInfoNotification_version_info
#include "bgs/low/pb/client/authentication_service.pb.h"
#include "bgs/low/pb/client/authentication_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace authentication {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static VersionInfo* VersionInfo_default_instance_;   // 0x0000000141D209A8
}  // namespace v1
}  // namespace authentication
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::authentication::v1::VersionInfo::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  number_ = 0u;
  patch_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  is_optional_ = false;
  kick_time_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::authentication::v1::VersionInfo::VersionInfo()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.authentication.v1.VersionInfo)
}

IBLIS_SHDTOR void bgs::protocol::authentication::v1::VersionInfo::SharedDtor() {
  if (patch_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete patch_;
  }
  if (this != VersionInfo_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::authentication::v1::VersionInfo::~VersionInfo() {
  // @@protoc_insertion_point(destructor:bgs.protocol.authentication.v1.VersionInfo)
  SharedDtor();
}

// 0x0000000141144430
::bgs::protocol::authentication::v1::VersionInfo* bgs::protocol::authentication::v1::VersionInfoNotification::mutable_version_info() {
  set_has_version_info();
  if (version_info_ == NULL) version_info_ = new ::bgs::protocol::authentication::v1::VersionInfo;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.authentication.v1.VersionInfoNotification.version_info)
  return version_info_;
}
