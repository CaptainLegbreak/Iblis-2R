// bgs::protocol::account::v1::GetAccountInfoResponse::New, as protoc wrote it in account_service.pb.cc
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
static GetAccountInfoResponse* GetAccountInfoResponse_default_instance_;   // 0x0000000141E0FF30
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::account::v1::GetAccountInfoResponse::SharedCtor() {
  _cached_size_ = 0;
  account_info_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::GetAccountInfoResponse::GetAccountInfoResponse()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.GetAccountInfoResponse)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::GetAccountInfoResponse::SharedDtor() {
  if (this != GetAccountInfoResponse_default_instance_) {
    delete account_info_;
  }
}

IBLIS_DTOR bgs::protocol::account::v1::GetAccountInfoResponse::~GetAccountInfoResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.GetAccountInfoResponse)
  SharedDtor();
}

// 0x0000000141217A10
bgs::protocol::account::v1::GetAccountInfoResponse* bgs::protocol::account::v1::GetAccountInfoResponse::New() const {
  return new GetAccountInfoResponse;
}
