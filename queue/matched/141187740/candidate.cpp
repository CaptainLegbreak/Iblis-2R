// bgs::protocol::account::v1::AccountStateTagged::New, as protoc wrote it in account_types.pb.cc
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
static AccountStateTagged* AccountStateTagged_default_instance_;   // 0x0000000141E0F920
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::account::v1::AccountStateTagged::SharedCtor() {
  _cached_size_ = 0;
  account_state_ = NULL;
  account_tags_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::AccountStateTagged::AccountStateTagged()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.AccountStateTagged)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::AccountStateTagged::SharedDtor() {
  if (this != AccountStateTagged_default_instance_) {
    delete account_state_;
    delete account_tags_;
  }
}

IBLIS_DTOR bgs::protocol::account::v1::AccountStateTagged::~AccountStateTagged() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.AccountStateTagged)
  SharedDtor();
}

// 0x0000000141187740
bgs::protocol::account::v1::AccountStateTagged* bgs::protocol::account::v1::AccountStateTagged::New() const {
  return new AccountStateTagged;
}
