// bgs::protocol::account::v1::GameAccountFlagUpdateRequest::New, as protoc wrote it in account_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/account_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static GameAccountFlagUpdateRequest* GameAccountFlagUpdateRequest_default_instance_;   // 0x0000000141E0FF18
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::account::v1::GameAccountFlagUpdateRequest::SharedCtor() {
  _cached_size_ = 0;
  game_account_ = NULL;
  flag_ = GOOGLE_ULONGLONG(0);
  active_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::GameAccountFlagUpdateRequest::GameAccountFlagUpdateRequest()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.GameAccountFlagUpdateRequest)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::GameAccountFlagUpdateRequest::SharedDtor() {
  if (this != GameAccountFlagUpdateRequest_default_instance_) {
    delete game_account_;
  }
}

IBLIS_DTOR bgs::protocol::account::v1::GameAccountFlagUpdateRequest::~GameAccountFlagUpdateRequest() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.GameAccountFlagUpdateRequest)
  SharedDtor();
}

// 0x000000014120F760
bgs::protocol::account::v1::GameAccountFlagUpdateRequest* bgs::protocol::account::v1::GameAccountFlagUpdateRequest::New() const {
  return new GameAccountFlagUpdateRequest;
}
