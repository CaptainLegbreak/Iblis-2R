// bgs::protocol::authentication::v1::VersionInfoNotification::New, as protoc wrote it in authentication_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/authentication_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace authentication {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static VersionInfoNotification* VersionInfoNotification_default_instance_;   // 0x0000000141E0FBC8
}  // namespace v1
}  // namespace authentication
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::authentication::v1::VersionInfoNotification::SharedCtor() {
  _cached_size_ = 0;
  version_info_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::authentication::v1::VersionInfoNotification::VersionInfoNotification()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.authentication.v1.VersionInfoNotification)
}

IBLIS_SHDTOR void bgs::protocol::authentication::v1::VersionInfoNotification::SharedDtor() {
  if (this != VersionInfoNotification_default_instance_) {
    delete version_info_;
  }
}

IBLIS_DTOR bgs::protocol::authentication::v1::VersionInfoNotification::~VersionInfoNotification() {
  // @@protoc_insertion_point(destructor:bgs.protocol.authentication.v1.VersionInfoNotification)
  SharedDtor();
}

// 0x00000001411CE5E0
bgs::protocol::authentication::v1::VersionInfoNotification* bgs::protocol::authentication::v1::VersionInfoNotification::New() const {
  return new VersionInfoNotification;
}
