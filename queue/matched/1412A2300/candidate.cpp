// bgs::protocol::session::v1::SessionIdentifier::New, as protoc wrote it in session_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#include "bgs/low/pb/client/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static SessionIdentifier* SessionIdentifier_default_instance_;   // 0x0000000141E10468
}  // namespace v1
}  // namespace session
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::session::v1::SessionIdentifier::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  game_account_ = NULL;
  session_id_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  account_id_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::session::v1::SessionIdentifier::SessionIdentifier()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.session.v1.SessionIdentifier)
}

IBLIS_SHDTOR void bgs::protocol::session::v1::SessionIdentifier::SharedDtor() {
  if (session_id_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete session_id_;
  }
  if (this != SessionIdentifier_default_instance_) {
    delete game_account_;
  }
}

IBLIS_DTOR bgs::protocol::session::v1::SessionIdentifier::~SessionIdentifier() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v1.SessionIdentifier)
  SharedDtor();
}

// 0x00000001412A2300
bgs::protocol::session::v1::SessionIdentifier* bgs::protocol::session::v1::SessionIdentifier::New() const {
  return new SessionIdentifier;
}
