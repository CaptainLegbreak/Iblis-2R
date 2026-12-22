// bgs::protocol::account::v1::SubscriberReference::~SubscriberReference, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static SubscriberReference* SubscriberReference_default_instance_;   // 0x0000000141E0F928
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::account::v1::SubscriberReference::SharedDtor() {
  if (this != SubscriberReference_default_instance_) {
    delete entity_id_;
    delete account_options_;
    delete account_tags_;
    delete game_account_options_;
    delete game_account_tags_;
  }
}

IBLIS_DTOR bgs::protocol::account::v1::SubscriberReference::~SubscriberReference() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.SubscriberReference)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::account::v1::SubscriberReference::SubscriberReference() {}

// 0x000000014117B200 thunk vdtor:bgs::protocol::account::v1::SubscriberReference
