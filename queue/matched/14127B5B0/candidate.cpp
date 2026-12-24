// bgs::protocol::session::v2::client::SessionState::mutable_billing, as protoc wrote it in session_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#define IBLIS_KEPT_SessionState_billing
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v2 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static BillingState* BillingState_default_instance_;   // 0x0000000141E102E0
}  // namespace client
}  // namespace v2
}  // namespace session
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::session::v2::client::BillingState::SharedCtor() {
  _cached_size_ = 0;
  benefactor_ = NULL;
  billing_enabled_ = false;
  free_session_ = false;
  using_life_time_license_ = false;
  using_subscription_ = false;
  consumption_game_time_ = 0u;
  expire_time_ms_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::session::v2::client::BillingState::BillingState()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.session.v2.client.BillingState)
}

IBLIS_SHDTOR void bgs::protocol::session::v2::client::BillingState::SharedDtor() {
  if (this != BillingState_default_instance_) {
    delete benefactor_;
  }
}

IBLIS_DTOR bgs::protocol::session::v2::client::BillingState::~BillingState() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v2.client.BillingState)
  SharedDtor();
}

// 0x000000014127B5B0
::bgs::protocol::session::v2::client::BillingState* bgs::protocol::session::v2::client::SessionState::mutable_billing() {
  set_has_billing();
  if (billing_ == NULL) billing_ = new ::bgs::protocol::session::v2::client::BillingState;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.session.v2.client.SessionState.billing)
  return billing_;
}
