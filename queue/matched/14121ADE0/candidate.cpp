// bgs::protocol::session::v1::GameSessionInfo::mutable_location, as protoc wrote it in session_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_GameSessionInfo_location
#include "bgs/low/pb/client/session_types.pb.h"
#include "bgs/low/pb/client/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static GameSessionLocation* GameSessionLocation_default_instance_;   // 0x0000000141D21238
}  // namespace v1
}  // namespace session
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::session::v1::GameSessionLocation::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  ip_address_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  country_ = 0u;
  city_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::session::v1::GameSessionLocation::GameSessionLocation()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.session.v1.GameSessionLocation)
}

IBLIS_SHDTOR void bgs::protocol::session::v1::GameSessionLocation::SharedDtor() {
  if (ip_address_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete ip_address_;
  }
  if (city_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete city_;
  }
  if (this != GameSessionLocation_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::session::v1::GameSessionLocation::~GameSessionLocation() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v1.GameSessionLocation)
  SharedDtor();
}

// 0x000000014121ADE0
::bgs::protocol::session::v1::GameSessionLocation* bgs::protocol::session::v1::GameSessionInfo::mutable_location() {
  set_has_location();
  if (location_ == NULL) location_ = new ::bgs::protocol::session::v1::GameSessionLocation;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.session.v1.GameSessionInfo.location)
  return location_;
}
