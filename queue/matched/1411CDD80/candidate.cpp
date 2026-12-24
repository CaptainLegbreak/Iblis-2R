// bgs::protocol::authentication::v1::VersionInfo::New, as protoc wrote it in authentication_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "bgs/low/pb/client/authentication_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace authentication {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static VersionInfo* VersionInfo_default_instance_;   // 0x0000000141E0FBC0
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

// 0x00000001411CDD80
bgs::protocol::authentication::v1::VersionInfo* bgs::protocol::authentication::v1::VersionInfo::New() const {
  return new VersionInfo;
}
