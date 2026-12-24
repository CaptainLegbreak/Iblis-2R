// bgs::protocol::account::v1::GameAccountState::mutable_raf_info, as protoc wrote it in account_types.pb.h
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
#define IBLIS_LOCAL
#define IBLIS_KEPT_GameAccountState_raf_info
#include "bgs/low/pb/client/account_types.pb.h"
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static RAFInfo* RAFInfo_default_instance_;   // 0x0000000141E0F830
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

IBLIS_SHCTOR void bgs::protocol::account::v1::RAFInfo::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  raf_info_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::RAFInfo::RAFInfo()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.RAFInfo)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::RAFInfo::SharedDtor() {
  if (raf_info_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete raf_info_;
  }
  if (this != RAFInfo_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::account::v1::RAFInfo::~RAFInfo() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.RAFInfo)
  SharedDtor();
}

// 0x0000000141171120
::bgs::protocol::account::v1::RAFInfo* bgs::protocol::account::v1::GameAccountState::mutable_raf_info() {
  set_has_raf_info();
  if (raf_info_ == NULL) raf_info_ = new ::bgs::protocol::account::v1::RAFInfo;
  // @@protoc_insertion_point(field_mutable:bgs.protocol.account.v1.GameAccountState.raf_info)
  return raf_info_;
}
