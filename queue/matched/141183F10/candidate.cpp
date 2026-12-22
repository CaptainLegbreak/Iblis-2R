// bgs::protocol::account::v1::GameSessionUpdateInfo::New, as protoc wrote it in account_types.pb.cc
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
static GameSessionUpdateInfo* GameSessionUpdateInfo_default_instance_;   // 0x0000000141E0F8B0
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::account::v1::GameSessionUpdateInfo::SharedCtor() {
  _cached_size_ = 0;
  cais_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::GameSessionUpdateInfo::GameSessionUpdateInfo()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.GameSessionUpdateInfo)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::GameSessionUpdateInfo::SharedDtor() {
  if (this != GameSessionUpdateInfo_default_instance_) {
    delete cais_;
  }
}

IBLIS_DTOR bgs::protocol::account::v1::GameSessionUpdateInfo::~GameSessionUpdateInfo() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.GameSessionUpdateInfo)
  SharedDtor();
}

// 0x0000000141183F10
bgs::protocol::account::v1::GameSessionUpdateInfo* bgs::protocol::account::v1::GameSessionUpdateInfo::New() const {
  return new GameSessionUpdateInfo;
}
