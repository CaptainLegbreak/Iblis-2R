// bgs::protocol::account::v1::GameLevelInfo::~GameLevelInfo, as protoc wrote it in account_types.pb.cc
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
static GameLevelInfo* GameLevelInfo_default_instance_;   // 0x0000000141E0F910
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::account::v1::GameLevelInfo::SharedDtor() {
  if (name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete name_;
  }
  if (this != GameLevelInfo_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::account::v1::GameLevelInfo::~GameLevelInfo() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.GameLevelInfo)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::account::v1::GameLevelInfo::GameLevelInfo() {}

// 0x00000001411808A0 thunk vdtor:bgs::protocol::account::v1::GameLevelInfo
