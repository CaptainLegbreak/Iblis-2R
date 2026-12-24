// bgs::protocol::session::v2::client::SessionState::mutable_session_id, as protoc wrote it in session_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_DTOR __declspec(noinline)
#define IBLIS_LOCAL
#define IBLIS_KEPT_SessionState_session_id
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v2 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static SessionId* SessionId_default_instance_;   // 0x0000000141D210F8
}  // namespace client
}  // namespace v2
}  // namespace session
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::session::v2::client::SessionId::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  account_id_ = GOOGLE_ULONGLONG(0);
  game_account_ = NULL;
  instance_id_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  region_ = 0u;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::session::v2::client::SessionId::SessionId()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.session.v2.client.SessionId)
}

// 0x00000001411F6A00
::bgs::protocol::session::v2::client::SessionId* bgs::protocol::session::v2::client::SessionState::mutable_session_id() {
  set_has_session_id();
  if (session_id_ == NULL) session_id_ = new ::bgs::protocol::session::v2::client::SessionId;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.session.v2.client.SessionState.session_id)
  return session_id_;
}
