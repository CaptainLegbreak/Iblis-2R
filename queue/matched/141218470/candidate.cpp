// bgs::protocol::account::v1::GetAccountPlatformRestrictionsResponse::~GetAccountPlatformRestrictionsResponse, as protoc wrote it in account_service.pb.cc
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
static GetAccountPlatformRestrictionsResponse* GetAccountPlatformRestrictionsResponse_default_instance_;   // 0x0000000141E0FEA8
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::account::v1::GetAccountPlatformRestrictionsResponse::SharedDtor() {
  if (this != GetAccountPlatformRestrictionsResponse_default_instance_) {
    delete restriction_info_;
  }
}

IBLIS_DTOR bgs::protocol::account::v1::GetAccountPlatformRestrictionsResponse::~GetAccountPlatformRestrictionsResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.GetAccountPlatformRestrictionsResponse)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::account::v1::GetAccountPlatformRestrictionsResponse::GetAccountPlatformRestrictionsResponse() {}

// 0x0000000141218470 thunk vdtor:bgs::protocol::account::v1::GetAccountPlatformRestrictionsResponse
