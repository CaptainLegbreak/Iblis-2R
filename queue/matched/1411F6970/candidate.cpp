// bgs::protocol::session::v2::client::BillingState::mutable_benefactor, as protoc wrote it in session_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#define IBLIS_KEPT_BillingState_benefactor
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "bgs/low/pb/client/api/client/v2/session_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace session {
namespace v2 {
namespace client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static BenefactorState* BenefactorState_default_instance_;   // 0x0000000141D210E0
}  // namespace client
}  // namespace v2
}  // namespace session
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::session::v2::client::BenefactorState::SharedCtor() {
  _cached_size_ = 0;
  benefactor_id_ = NULL;
  registered_location_ = false;
  activated_ = false;
  igr_paid_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::session::v2::client::BenefactorState::BenefactorState()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.session.v2.client.BenefactorState)
}

IBLIS_SHDTOR void bgs::protocol::session::v2::client::BenefactorState::SharedDtor() {
  if (this != BenefactorState_default_instance_) {
    delete benefactor_id_;
  }
}

IBLIS_DTOR bgs::protocol::session::v2::client::BenefactorState::~BenefactorState() {
  // @@protoc_insertion_point(destructor:bgs.protocol.session.v2.client.BenefactorState)
  SharedDtor();
}

// 0x00000001411F6970
::bgs::protocol::session::v2::client::BenefactorState* bgs::protocol::session::v2::client::BillingState::mutable_benefactor() {
  set_has_benefactor();
  if (benefactor_ == NULL) benefactor_ = new ::bgs::protocol::session::v2::client::BenefactorState;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.session.v2.client.BillingState.benefactor)
  return benefactor_;
}
